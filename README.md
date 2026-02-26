# Arduino-Projector_lens_shutter
Program to control a homemade projector lens shutter with an IR remote. It's coded for an Attiny85.

## Overview
This project is an Arduino-based that I made to control the opening and closing of a homemade projector lens shutter with an IR remote. A manual button is also available, but it shorts both position inputs (opened and closed) at the same time (situation which can't normally happen) due to the limited pin availability of the Attiny85. The position switches are mercury filled glass bulbs. The shutter is preventing direct sunlight to enter the projector's lens when not in use.

## Features
- Basic automation functions, loops and logic  
- Commented and structured code for readability

## Skills Highlighted
- Programming in C/C++ for microcontrollers
- Basic electronics and automation principles

## Usage
1. Open `Projector_lens_shutter_v2025-03.ino` in Arduino IDE  
2. Upload to the Arduino board
3. Connect the input and output as per requirements
4. Test the program
