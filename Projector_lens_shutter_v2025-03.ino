#include "IRLremote.h"
#define pinIR 2
CHashIR IRLremote;

const uint8_t PinOuvert = 1; // INPUT-Probe shutter opened on pin 1.
const uint8_t PinFerme = 4; // INPUT-Probe shutter closed on pin 1.
const uint8_t PinOuvrir = 0; // OUTPUT-Open shutter on pin 2.
const uint8_t PinFermer = 3; // OUTPUT-Close shutter on pin 3.
bool PosPrec = 1; // Variable to determine the previous position of the shutter. 0 for open and 1 for closed.
bool EntreeIRO = 0; // Intermediate variable for the IR input opened.
bool EntreeIRF = 0; // Intermediate variable for the IR input closed.
bool EntreeO = 0; // Intermediate variable for the input opened.
bool EntreeF = 0; // Intermediate variable for the input closed.
bool SortieO = 0; // Intermediate variable for the output open.
bool SortieF = 0; // Intermediate variable for the output close.
bool SortieBoucle = 0; // Variable to exit loops.
unsigned long currentMillis; // Used for the milliseconds since the program started.
unsigned long MinuterieMillis; // Used to limit the opening and closing time.
unsigned long BoutonMillis; // Used for the manual button.
const uint16_t Delay = 4000; // Used to limit the opening and closing time.
const uint16_t DelayBouton = 2000; // Used for the manual button.

void setup() {
  IRLremote.begin(pinIR);
  pinMode (PinOuvert, INPUT);
  pinMode (PinFerme, INPUT);
  pinMode (PinOuvrir, OUTPUT);
  pinMode (PinFermer, OUTPUT);

  // At power up, if for some reason, the shutter is already opened, close it.
  EntreeF = digitalRead(PinFerme);
  if (EntreeF == 0) {
    FonctionF();
  }
}

void loop() {

  /* IR remote codes :
    Up arrow button = 0xBFE2B65A
    Down arrow button = 0xBF4E25A
  */

  // Used for the milliseconds since the program started.
  currentMillis = millis();

  // Reading of the IR buttons from the remote.
   if ((IRLremote.available()) && (EntreeIRO == 0) && (EntreeIRF == 0)) {
    auto data = IRLremote.read();

    // Open the shutter command.
    if ((data.command == 0xBF4E25A) && (EntreeF == 1)) {
      EntreeIRO = 1;
    }

    // Close the shutter command.
    if ((data.command == 0xBFE2B65A) && (EntreeO == 1)) {
      EntreeIRF = 1;
    }
  }

  // Digital inputs reading.
  EntreeO = digitalRead(PinOuvert);
  EntreeF = digitalRead(PinFerme);

  // Commands management.
  // Local button opening and closing commands. Limited number of input forced to used this arrangement based on timer. It short both inputs at the same time, which can't normally happen.
  // If the shutter is opened, close it.
  if ((EntreeO == 1) && (EntreeF == 1) && (PosPrec == 0)) {
    BoutonMillis = millis(); // Put the button timer to 0.
    while ((currentMillis - BoutonMillis) < DelayBouton){
      currentMillis = millis(); // Count how many milliseconds since the loop started.
    }
    EntreeO = 0;
    EntreeF = 0;
    FonctionF();
  }
  // If the shutter is closed, open it.
  if ((EntreeO == 1) && (EntreeF == 1) && (PosPrec == 1)) {
    BoutonMillis = millis(); // Put the button timer to 0.
    while ((currentMillis - BoutonMillis) < DelayBouton){
      currentMillis = millis(); // Count how many milliseconds since the loop started.
    }
    EntreeO = 0;
    EntreeF = 0;
    FonctionO();
  }

  // IR opening command.
  if ((EntreeIRO == 1) && (EntreeF == 1)) {
    FonctionO();
  }

  // IR closing command.
  if ((EntreeIRF == 1) && (EntreeO == 1)) {
    FonctionF();
  } 
}

// Opening function.
void FonctionO() {
  MinuterieMillis = millis(); // Put the timer to 0.
  while (SortieBoucle == 0) {
    if (EntreeO == 1) {
      SortieBoucle = 1;
    }
    else if ((currentMillis - MinuterieMillis) >= Delay) {
      SortieBoucle = 1;
    }
    else {
      SortieBoucle = 0;
    }
    currentMillis = millis(); // Count how many milliseconds since the loop started.
    EntreeO = digitalRead(PinOuvert);   
    SortieO = 1;
    digitalWrite (PinOuvrir, SortieO);
  }
  SortieBoucle = 0;
  SortieO = 0;
  digitalWrite (PinOuvrir, SortieO);
  EntreeIRO = 0;
  PosPrec = 0;
}

// Closing function.
void FonctionF() {
  MinuterieMillis = millis(); // Put the timer to 0.
  while (SortieBoucle == 0) {
    if (EntreeF == 1) {
      SortieBoucle = 1;
    }
    else if ((currentMillis - MinuterieMillis) >= Delay) {
      SortieBoucle = 1;
    }
    else {
      SortieBoucle = 0;
    }
    currentMillis = millis(); // Count how many milliseconds since the loop started.
    EntreeF = digitalRead(PinFerme);
    SortieF = 1;
    digitalWrite (PinFermer, SortieF);
  }
  SortieBoucle = 0;
  SortieF = 0;
  digitalWrite (PinFermer, SortieF);
  EntreeIRF = 0;
  PosPrec = 1;
}