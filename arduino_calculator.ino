#include <IRremote.h>
#include <LiquidCrystal.h>
#include <math.h>
#include <stdint.h>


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

// Set when the expression is invalid. Clear dismisses it.
int invalid_state = 0;

void show_error() {
  // 20 characters wrap onto the second row; spaces clear what was there before.
  lcd.setCursor(0, 0);
  lcd.print("Error, reset Arduino");
  lcd.print("            ");
}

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
  invalid_state = 1;
  show_error();
}

/// `extern "C"` is the way C++ code can call C code
extern "C" void debug_arduino(char *message) {
  Serial.println(message);
}

// Print one LCD row. The display keeps old characters unless they are overwritten,
// so a cleared string must still write all 16 columns.
void print_lcd_row(char first, char *rest) {
  lcd.print(first);
  lcd.print(rest);
  int shown = 1 + (int)strlen(rest);
  while (shown < 16) {
    lcd.print(' ');
    shown++;
  }
}


/// instead of `int main()`, Arduino uses `setup()` and `loop()`
/// `loop()` is called repeatedly after setup()
void loop() {
  // ask the IR reciever to decode the recieved signal
  // and store it in the `results` variable
  // if a signal is recieved, this will be true
  if (irrecv.decode(&results)) {
    uint32_t result = results.value;
    
    if (invalid_state == 1) {
      if (result == Clear) {
        invalid_state = 0;
        clear_string(input);
        clear_string(output);
      } else {
        irrecv.resume();
        show_error();
        return;
      }
    } else if (result == EqualSign) {
        /// if the signal is "=", then calculate the result
        Operation *operation = string_to_operation(string_data(input));
        if (invalid_state == 0 && operation != NULL) {
          double value = evaluate_operation(operation);
          String *result_string = new_string_from_double(value);
          set_string(output, string_data(result_string));
          free_string(result_string);
        }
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

  if (invalid_state == 1) {
    // display the error message
    show_error();
  } else if (strlen(string_data(input)) == 0 && strlen(string_data(output)) == 0) {
    // display the help message
    lcd.setCursor(0,0);
    lcd.print("input: +-*/()0-9");
    lcd.setCursor(0,1);
    lcd.print("calc:= | clear:C");
  } else {
    // syncronize the first line of the LCD with the input
    lcd.setCursor(0,0);
    char *last_fifteen_input = last_fifteen(string_data(input));
    char first_input = before_last_fifteen(string_data(input));
    print_lcd_row(first_input, last_fifteen_input);

    // syncronize the second line of the LCD with the output
    lcd.setCursor(0,1);
    char *last_fifteen_output = last_fifteen(string_data(output));
    char first_output = before_last_fifteen(string_data(output));
    print_lcd_row(first_output, last_fifteen_output);
  }
}

