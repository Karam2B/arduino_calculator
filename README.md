# Arduino Calculator
Arduino calculator implemented in C that supported composing basic mathamatical operation, controlled via a remote control and results displayed in an LCD.

## Hardware part
hardware parts used in this project:

    1. display screen
    2. IR remote controller
    3. Arduino Uno

## Project components
The project is composed of five main components:

    1. Hardware integration: bridge the hardware with other software components 
    2. operation: a user-defined dynamically-allocated struct to support:
        - +, -, *, /
        - nesting operation
       So operations like "1+(4/3)" are supported
    3. string: dynamically-allocated, this is no theoritical limit to how long an input has to be
    4. decoding: parsing strings to operation
    5. testing suite: contain many unit test that make sure hardware features are not broken
    
