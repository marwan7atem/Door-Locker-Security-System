# Door-Locker-Security-System
A secure door locker system using two ATmega32 MCUs. Features password authentication via keypad, stored in EEPROM. Includes UART communication, PIR motion sensing, motor control, and a buzzer alarm. Implements layered drivers for GPIO, I2C, UART, PWM, and more.

# Dual-MCU Door Locker Security System

A robust, password-based door security system utilizing two ATmega32 microcontrollers (HMI_ECU & Control_ECU) communicating via UART. Implements secure authentication with external EEPROM storage, motor control, and motion detection.

## Features

- **Password Authentication**: Set, verify, and change a 5-digit password stored securely in external EEPROM.
- **Dual-MCU Architecture**: Separates Human-Machine Interface (keypad, LCD) from Control Logic (motor, sensors) for modularity.
- **Enhanced Security**: System locks for one minute with buzzer alarm after three consecutive failed attempts.
- **Motion-Activated Door Control**: A PIR sensor holds the door open while motion is detected and triggers locking afterward.
- **Comprehensive Drivers**: Implemented drivers for Keypad, LCD, UART, I2C, EEPROM, PWM, DC Motor, Timer, Buzzer, and PIR sensor.

## Hardware Components

- **Microcontrollers**: 2x ATmega32
- **Input**: 4x4 Keypad, PIR Motion Sensor
- **Display**: 16x2 LCD (8-bit mode)
- **Storage**: External EEPROM (I2C)
- **Actuators**: DC Motor (with H-Bridge), Buzzer
- **Communication**: UART between MCUs

## System Operation

1.  **Initial Setup**: User creates and confirms a new 5-digit password.
2.  **Main Menu**: Options to `+` Open Door or `-` Change Password.
3.  **Access Control**: Enter password to unlock door; motor turns for 15s, held open by PIR detection.
4.  **Security Lockout**: Three failed attempts trigger a 1-minute system lock with buzzer alarm.

## Project Structure

The code follows a layered architecture across two ECUs:
- **HMI_ECU**: Handles Keypad, LCD, and UART communication.
- **Control_ECU**: Manages Password logic (EEPROM), Motor (PWM), Buzzer, PIR Sensor, and UART.

---

<img width="929" height="653" alt="Screenshot 2025-09-03 182006" src="https://github.com/user-attachments/assets/ed07e9cc-48fe-4e5a-92b5-47a024d7c6cc" />


## Getting Started

### Prerequisites
- Simulator: Proteus (With PIR Sensor Library)
- IDE: Atmel Studio

### Installation
1.  Clone the repository.
2.  Open the `HMI_ECU` and `Control_ECU` projects in Atmel Studio.
3.  Build and generate HEX files for both microcontrollers.
4.  Load the HEX files into the respective MCUs in the Proteus simulation.
5.  Run the simulation to test the system functionality.

## License

This project was developed as part of the Embedded Systems Diploma from Edges For Training.
