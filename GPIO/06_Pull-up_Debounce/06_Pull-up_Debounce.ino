/*
  Arduino Course by MyTechWaifu

  Example: Internal Pull-up and Software Debouncing

  Classic Arduino implementation using millis().

  Board:
    Arduino Nano (ATmega328P, 5V)

  Wiring:
    Connect a normally open button between D2 and GND.

    Alternatively, use a Dupont wire instead
    of a physical button.

  INPUT_PULLUP logic:

    Button released = HIGH
    Button pressed  = LOW

  The built-in LED turns on when the button is pressed.

  Software debouncing prevents short and unstable
  signal changes from affecting the LED.
*/


// Digital pin connected to the button.
const uint8_t BUTTON_PIN = 2;

// Serial communication speed.
const uint32_t SERIAL_BAUD = 115200;

// The input must remain unchanged for at least
// 50 milliseconds before we accept its new state.
const uint16_t DEBOUNCE_MS = 50;


// Most recently observed raw input state.
//
// "Raw" means the state has not yet passed
// through the debounce filter.
uint8_t lastRawState = HIGH;


// Last accepted, stable button state.
//
// This variable changes only after the signal
// has remained stable for DEBOUNCE_MS.
uint8_t stableState = HIGH;


// The moment when the raw input last changed.
//
// millis() returns an unsigned 32-bit value
// on a classic Arduino Nano.
uint32_t lastChangeTime = 0;


/*
  Update the LED and print the accepted button state.

  This function is called only after a valid
  button state change has been detected.
*/
void reportButtonState()
{
    // INPUT_PULLUP uses active-low logic.
    //
    // LOW means the button is pressed.
    // HIGH means the button is released.

    if (stableState == LOW)
    {
        // Button pressed: turn the LED on.
        digitalWrite(LED_BUILTIN, HIGH);

        Serial.println("Button: PRESSED | LED: ON");
    }
    else
    {
        // Button released: turn the LED off.
        digitalWrite(LED_BUILTIN, LOW);

        Serial.println("Button: RELEASED | LED: OFF");
    }
}


void setup()
{
    // Initialize serial communication.
    Serial.begin(SERIAL_BAUD);


    // Configure the input and enable
    // its internal pull-up resistor.
    //
    // The pin will read HIGH when the button is open.
    pinMode(BUTTON_PIN, INPUT_PULLUP);


    // Configure the built-in LED as an output.
    pinMode(LED_BUILTIN, OUTPUT);


    // Read the initial button state.
    //
    // Both variables initially contain the same
    // value to establish a starting state.
    lastRawState = digitalRead(BUTTON_PIN);
    stableState = lastRawState;


    // Initialize the debounce timer.
    lastChangeTime = millis();


    // Display the initial button state.
    reportButtonState();
}


void loop()
{
    // Read the current raw state of the button.
    //
    // This value may change rapidly during
    // mechanical contact bounce.
    uint8_t rawState = digitalRead(BUTTON_PIN);


    // Check whether the raw input state has changed.
    if (rawState != lastRawState)
    {
        // Remember the new raw state.
        lastRawState = rawState;

        // Restart the debounce timer.
        //
        // Every additional contact bounce
        // restarts this waiting interval.
        lastChangeTime = millis();
    }


    // Calculate how much time has passed
    // since the most recent raw state change.
    //
    // Unsigned subtraction makes this calculation
    // work correctly across millis() wraparound.

    uint32_t elapsedTime =
        millis() - lastChangeTime;


    // Check whether the signal has remained
    // unchanged for at least DEBOUNCE_MS.
    if (elapsedTime >= DEBOUNCE_MS)
    {
        // Check whether the stable state
        // actually needs to be updated.
        if (lastRawState != stableState)
        {
            // Accept the new button state.
            stableState = lastRawState;


            // Update the LED and print the result.
            reportButtonState();
        }
    }


    // There is no delay() in this loop.
    //
    // The microcontroller remains free to execute
    // other instructions while waiting for the
    // button signal to become stable.
}
