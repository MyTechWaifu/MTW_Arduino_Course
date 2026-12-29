/*
  Arduino Course by MyTechWaifu

  Example: Digital Input
  Classic Arduino implementation

  Board:
    Arduino Nano (ATmega328P, 5V)

  Wiring:
    Connect digital pin D2 to GND or 5V.

  When D2 is connected to GND:
    The built-in LED turns OFF.

  When D2 is connected to 5V:
    The built-in LED turns ON.

  When D2 is disconnected:
    The input is floating and its state is undefined.

  No external LED is required.
*/


// Digital pin used as an input.
const uint8_t INPUT_PIN = 2;

// Serial communication speed.
const uint32_t SERIAL_BAUD = 115200;

// Delay between measurements.
const uint16_t READ_INTERVAL_MS = 256;


void setup()
{
    // Initialize serial communication.
    Serial.begin(SERIAL_BAUD);


    // Configure D2 as a digital input.
    //
    // INPUT means that the microcontroller
    // receives a signal through this pin.
    //
    // The internal pull-up resistor is disabled.
    pinMode(INPUT_PIN, INPUT);


    // Configure the built-in LED as an output.
    //
    // On a classic Arduino Nano,
    // LED_BUILTIN normally represents digital pin 13.
    pinMode(LED_BUILTIN, OUTPUT);


    // Turn the LED off initially.
    digitalWrite(LED_BUILTIN, LOW);
}


void loop()
{
    // Read the digital input.
    //
    // Unlike analogRead(), digitalRead()
    // returns a logical state:
    //
    // LOW  - logical zero
    // HIGH - logical one

    uint8_t inputState = digitalRead(INPUT_PIN);


    // Copy the input state to the LED output.
    //
    // If D2 is HIGH, the LED turns on.
    // If D2 is LOW, the LED turns off.
    //
    // We can directly pass the result of
    // digitalRead() to digitalWrite().

    digitalWrite(LED_BUILTIN, inputState);


    // Print the current input state.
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


    // Wait before reading the input again.
    delay(READ_INTERVAL_MS);
}
