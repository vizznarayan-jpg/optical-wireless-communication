# Optical Wireless Communication System

## Project Overview
A laser-based optical wireless communication prototype designed to transmit text using light signals and receive the data through an optical receiver.

## Hardware Components
- Arduino Uno – Transmitter
- Arduino Uno – Receiver
- Laser transmitter module
- R-0423 optical receiver module
- ESP32 development board
- 0.96-inch OLED display

## Working Principle
1. The transmitter Arduino converts text into binary data.
2. The laser transmits data using light pulses.
3. The R-0423 receiver detects the optical signal.
4. The receiving Arduino decodes and validates the received frame.
5. ESP32 receives the message through UART.
6. OLED displays the received message.
7. ThingSpeak monitors communication data through Wi-Fi.

## Key Features
- Laser-based wireless text transmission
- Serial data framing
- XOR checksum validation
- OLED message display
- ESP32 cloud monitoring

## Technologies Used
- Embedded C/C++
- Arduino Uno
- ESP32
- UART Communication
- Optical Communication
- OLED Display
- ThingSpeak

## Project Demonstration
Project photographs and circuit connections  will be added here.

## Author
Viswanarayan M

Electronics and Communication Engineering  
Vellore Institute of Technology

