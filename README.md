# Arduino Calculator
Arduino calculator implemented in C that supported composing basic mathamatical operation, controlled via a remote control and show the results on an LCD screen.

## User interface
The device starts with basic instruction on how to use, once an input is entered via the remote control, it will displayed on the LCD, if there is any bugs or the user calculate invalid input, a message will be displayed asking the user to reset the arduino.

## Project components
The project is composed of five main components:

    1. Hardware integration: bridge the hardware with other software components 
    2. operation: a user-defined dynamically-allocated struct to support:
        - +, -, *, /
        - nesting operation
       So operations like "1+(4/3)" are supported
    3. string: to store the state of the calculator. Dynamically-allocated, this is no theoritical limit to how long an input has to be
    4. decoding: parsing string to operation
    5. testing suite: contain many unit tests that make sure software features are not broken


## Hardware part
hardware parts used in this project:

    1. display screen (NHD-0216K1Z)
    2. IR remote controller (OSEPP IR Receiver)
    3. Arduino Uno R3
 
