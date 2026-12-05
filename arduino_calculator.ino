#include <IRremote.h>
#include <LiquidCrystal.h>
#include <math.h>

#include "arduino.h"
#include "decoding.h"
#include "operation.h"
#include "string.h"

// initialize an instance of LiquidCrystal, the arguments are the pins the LCD is connected to
LiquidCrystal lcd = LiquidCrystal(12, 11, 5, 4, 3, 2);

// intitialize an instance of IR reciever, the argument is the pin the IR reciever is connected to
IRrecv irrecv = IRrecv(10);

// results is where the recieved IR signal is stored
// `decode_results` is a type provided by the `IRremote` library
decode_results results;

String *input;
String *output;

/// instead of `int main()`, Arduino uses `setup()` and `loop()`
/// `setup()` is called once when the Arduino starts
void setup() {
  // start communication protocol for the microcontrolller with speed of 9600 baud
  Serial.begin(9600);
  
  // start the LCD screen with 16 columns and 2 rows
  lcd.begin(16, 2);

  // start recieving IR signals
  irrecv.enableIRIn();

  // initialize the input and output strings
  input = new_string();
  output = new_string();
}

/// `extern "C"` is the way C++ code can call C code
extern "C" void abort_arduino(char *reason) {
  Serial.println(reason);
  lcd.print("Error, reset Arduino");
  while (true) {
    delay(1000);
  }
}

/// `extern "C"` is the way C++ code can call C code
extern "C" void debug_arduino(char *message) {
  Serial.println(message);
}


/// instead of `int main()`, Arduino uses `setup()` and `loop()`
/// `loop()` is called repeatedly after setup()
void loop() {
  // ask the IR reciever to decode the recieved signal
  // and store it in the `results` variable
  // if a signal is recieved, this will be true
  if (irrecv.decode(&results)) {
    unsigned long result = results.value;

    if (result == EqualSign) {
        /// if the signal is "=", then calculate the result
        Operation *operation = string_to_operation(string_data(input));
        double value = evaluate_operation(operation);
        String *result_string = new_string_from_double(value);
        set_string(output, string_data(result_string));
        free_string(result_string);
        free_operation(operation);
    } else if (result == Clear) {
        // if the signal is "C", then clear the input and output
        clear_string(input);
        clear_string(output);
    } else {
        // any other case means to append the character to the input
        char result_character = char_from_arduino_input(result);
        if (result_character != '\0') {
            append_string(input, result_character);
        } 
    }

    // indicate the IR reciever to continue recieving signals
    irrecv.resume(); 
  } // endif irrecv.decode(&results)

  // syncronize the first line of the LCD with the input
  lcd.setCursor(0,0);
  char *last_fifteen_input = last_fifteen(string_data(input));
  char first_input = before_last_fifteen(string_data(input));
  lcd.print(first_input);
  lcd.print(last_fifteen_input);
  
  // syncronize the second line of the LCD with the output
  lcd.setCursor(0,1);
  char *last_fifteen_output = last_fifteen(string_data(output));
  char first_output = before_last_fifteen(string_data(output));
  lcd.print(first_output);
  lcd.print(last_fifteen_output);
}

