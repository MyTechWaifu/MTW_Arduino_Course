/*
  Arduino Course by MyTechWaifu

  Example: Digital Input
  MTW TinyLoopScheduler implementation

  Board:
    Arduino Nano (ATmega328P, 5V)

  Wiring:
    D2 -> GND or 5V

  The built-in LED follows the digital input state.

  Required library:
    MTW TinyLoopScheduler
*/


#include <MTW_TinyLoopScheduler.h>


// Digital input pin.
const uint8_t INPUT_PIN = 2;

// Serial communication speed.
const uint32_t SERIAL_BAUD = 115200;

// Input reading interval in milliseconds.
const uint16_t READ_INTERVAL_MS = 256;


/*
  Read the digital input, update the LED
  and print the current state.

  This function is a periodic scheduler callback.
*/
void readDigitalInput()
{
    // Read the current logical state of D2.
    //
    // digitalRead() returns either HIGH or LOW.
    uint8_t inputState = digitalRead(INPUT_PIN);


    // Copy the input state to the built-in LED.
    digitalWrite(LED_BUILTIN, inputState);


    // Print the current digital input state.
    Serial.print("D2: ");

    if (inputState == HIGH)
    {
        Serial.print("HIGH");
    }
    else
    {
        Serial.print("LOW");
    }


    // Print the current LED state.
    Serial.print(" | LED: ");

    if (inputState == HIGH)
    {
        Serial.println("ON");
    }
    else
    {
        Serial.println("OFF");
    }


    // The function ends without a blocking delay.
    //
    // TinyLoopScheduler controls the time
    // between individual function executions.
}


void setup()
{
    // Start serial communication.
    Serial.begin(SERIAL_BAUD);


    // Configure D2 as an input.
    //
    // No internal pull-up resistor is enabled.
    pinMode(INPUT_PIN, INPUT);


    // Configure the built-in LED as an output.
    pinMode(LED_BUILTIN, OUTPUT);

    // Set its initial state.
    digitalWrite(LED_BUILTIN, LOW);


    // Initialize the scheduler.
    tinyls::init();


    // Register readDigitalInput() as a repeating task.
    //
    // The function will be executed every 256 ms.
    tinyls::every(
        readDigitalInput,
        READ_INTERVAL_MS
    );
}


void loop()
{
    // Continuously process scheduled tasks.
    tinyls::tick();
}
