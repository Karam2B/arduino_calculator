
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


void loop() {
  // ask the IR reciever to decode the recieved signal
  // and store it in the `results` variable
  // if a signal is recieved, this will be true
  if (irrecv.decode(&results)) {
    unsigned long result = results.value;


    if (result == EqualSign) {
        /// if the signal is "=", then calculate the result
        Operation *operation = string_to_operation(input);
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

    irrecv.resume(); 
  } 

  // syncronize the first line of the LCD with the input
  lcd.setCursor(0,0);
  struct SixteenCharacters input_sixteen_characters = display_sixteen_characters(input);
  lcd.print(input_sixteen_characters.first_character);
  lcd.print(input_sixteen_characters.rest);
  
  // syncronize the second line of the LCD with the output
  lcd.setCursor(0,1);
  struct SixteenCharacters output_sixteen_characters = display_sixteen_characters(output);
  lcd.print(output_sixteen_characters.first_character);
  lcd.print(output_sixteen_characters.rest);
}

