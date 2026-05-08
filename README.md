Title: Password Touchscreen Device Control System

Overview
This project controls various devices using an integrated password authentication system and a touchscreen interface. It is designed to provide secure access to hardware peripherals like LEDs and motors using the LPC2148 Microcontroller.


How It Works:

1. Authentication: The system prompts the user to enter a 4-digit password using a 4x4 Matrix Keypad.
2. Verification: The entered password is automatically verified against the one stored securely in an external I2C EEPROM.
3. Activation & Feedback: 
   Success: A Green LED (P0.16) activates, and the touchscreen interface is enabled to control other devices.
   Failed: A Red LED (P0.17) indicates an incorrect password. After 3 consecutive failed attempts, the system prompts the user to reset/create a new password.
4. Device Control: Upon successful login, the user can control connected hardware via the touchscreen. Touchscreen inputs are read over UART0 (9600 baud).

Hardware Components & Pin Configuration:
1. NXP LPC2148 Microcontroller (ARM7TDMI-S)
The brain of the system, handling keypad inputs, EEPROM communication via I2C, LCD display, and Touchscreen inputs via UART.

2. LCD Display (16x2)
   Used in 8-bit mode to display prompts and status messages.
   Data Lines (D0-D7): P0.5 to P0.12
   Control Line RS   : P0.14
   Control Line RW   :  P0.13 
   Control Line EN   :  P0.15

3. Matrix Keypad (4x4)
   Rows (R0-R3)     :  P1.16 to P1.19
   Columns (C0-C3)  :  P1.20 to P1.23

4. Touchscreen Interface (UART0)
   Baud Rate    : 9600 bps
   TxD0 / RxD0  : Used for touchscreen serial data.
s
5. I2C EEPROM (Slave Address: 0x50)
   Stores the internal password securely so it is not lost upon a power reboot.
   Uses standard I2C connection via the LPC2148 hardware pins.

6. Output Indicators (LEDs)
   Green LED (Success) : P0.16
   Red LED (Failure)   : P0.17
   Interrupt LED       : P0.18



 Setup and Installation
1. Clone or download this repository.
2. Open the /code/ directory in Keil uVision and create a new project with the provided source files.
3. Select the target microcontroller as NXP LPC2148.
4. Compile and build the project to generate a .hex executable file.
5. Flash the .hex file to the physical board using Flash Magic via the serial COM port.

Author
Avinash Chukka
