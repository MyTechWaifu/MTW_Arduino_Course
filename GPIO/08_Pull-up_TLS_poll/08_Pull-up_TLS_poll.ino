/*
  Arduino Course by MyTechWaifu

  Example: Internal Pull-up and Debouncing

  MTW TinyLoopScheduler implementation:

    poll()  - Continuous button monitoring
    after() - Delayed button state confirmation
    post()  - Independent Serial output

  Board:
    Arduino Nano (ATmega328P, 5V)

  Wiring:

    D2 ------ Button ------ GND

  Alternatively, connect and disconnect
  a Dupont wire between D2 and GND.

  INPUT_PULLUP logic:

    HIGH - Button released
    LOW  - Button pressed

  This example does not use hardware interrupts.

  No blocking delays.
  No direct millis() calls.
  No manual debounce timestamp calculations.
*/


// Enable the required scheduler subsystems.
#define TLS_POLL     TLS_ENABLE
#define TLS_DELAYED  TLS_ENABLE
#define TLS_POSTED   TLS_ENABLE

#include <MTW_TinyLoopScheduler.h>


// ============================================================
// CONFIGURATION
// ============================================================


// Digital input connected to the button.
const uint8_t BUTTON_PIN = 2;


// Serial communication speed.
const uint32_t SERIAL_BAUD = 115200;


// Time between detecting a possible button event
// and confirming its electrical state.
const uint16_t DEBOUNCE_MS = 50;


// ============================================================
// SHARED DATA
// ============================================================


// Last accepted button state.
//
// The polling callback compares the physical input
// against this value to detect possible changes.
uint8_t stableButtonState = HIGH;


// Indicates whether a delayed confirmation
// task is currently pending.
bool debouncePending = false;


// ============================================================
// POSTED TASK: SERIAL OUTPUT
// ============================================================


/*
  Print the confirmed button state.

  This function is executed as an independent
  one-shot POSTED callback.

  It does not read the GPIO.
  It does not filter contact bounce.
  It does not update the LED.

  It only reports the accepted state.
*/
void printButtonState()
{
    // Convert the electrical state
    // into a human-readable button state.
    if (stableButtonState == LOW)
    {
        Serial.println("Button: PRESSED | LED: ON");
    }
    else
    {
        Serial.println("Button: RELEASED | LED: OFF");
    }
}


// ============================================================
// DELAYED TASK: BUTTON CONFIRMATION
// ============================================================


/*
  Confirm the button state after waiting
  for the debounce interval.

  This function is scheduled using after().

  It executes only once for each scheduled
  confirmation.
*/
void confirmButtonState()
{
    // Read the physical button input again.
    //
    // The signal has had approximately
    // 50 milliseconds to settle.
    uint8_t currentState = digitalRead(BUTTON_PIN);


    // Check whether the current physical state
    // differs from the accepted button state.
    if (currentState != stableButtonState)
    {
        // Accept the new state.
        stableButtonState = currentState;


        // Update the built-in LED.
        //
        // With INPUT_PULLUP:
        //
        // LOW input means pressed,
        // so the LED must be turned on.
        digitalWrite(
            LED_BUILTIN,
            stableButtonState == LOW ? HIGH : LOW
        );


        // Schedule the Serial output separately.
        //
        // The POSTED callback will report
        // the confirmed button state.
        tinyls::post(printButtonState);
    }


    // Confirmation is complete.
    //
    // Allow watchButton() to resume
    // reading and monitoring the physical input.
    debouncePending = false;


    // There is no need to remove this task.
    //
    // after() callbacks execute only once.
}


// ============================================================
// PERMANENT POLL TASK: BUTTON MONITORING
// ============================================================


/*
  Continuously monitor the button input.

  This callback is permanently registered
  using poll().

  Its responsibility is to detect possible
  button state changes and schedule
  delayed confirmation.

  It does not perform the waiting process itself.
*/
void watchButton()
{
    // If a delayed confirmation is already pending,
    // there is no reason to continue reading
    // the physical input.
    //
    // The scheduled confirmation callback
    // will read it when the waiting interval expires.
    if (debouncePending)
    {
        return;
    }


    // Read the current physical input state.
    uint8_t currentState = digitalRead(BUTTON_PIN);


    // Compare the physical input against
    // the previously accepted button state.
    //
    // If both values are equal,
    // nothing has changed.
    if (currentState == stableButtonState)
    {
        return;
    }


    // A possible button press or release
    // has been detected.
    //
    // Mark the confirmation task as pending.
    debouncePending = true;


    // Schedule a delayed confirmation callback.
    //
    // TinyLoopScheduler will execute
    // confirmButtonState() after DEBOUNCE_MS.
    //
    // We do not need delay(), millis(),
    // manual counters or timestamps.
    tinyls::after(
        confirmButtonState,
        DEBOUNCE_MS
    );


    // Return control to the scheduler.
    //
    // Other registered tasks can continue
    // executing while the confirmation is pending.
}


// ============================================================
// SETUP
// ============================================================


void setup()
{
    // Initialize serial communication.
    Serial.begin(SERIAL_BAUD);


    // Configure the button input.
    //
    // The internal pull-up resistor keeps
    // the input HIGH when the button is open.
    pinMode(BUTTON_PIN, INPUT_PULLUP);


    // Configure the built-in LED as an output.
    pinMode(LED_BUILTIN, OUTPUT);


    // Read the initial button state.
    stableButtonState = digitalRead(BUTTON_PIN);


    // Set the initial LED state.
    digitalWrite(
        LED_BUILTIN,
        stableButtonState == LOW ? HIGH : LOW
    );


    // Initialize TinyLoopScheduler.
    tinyls::init();


    // Register the permanent polling task.
    //
    // POLL callbacks do not require
    // a predefined execution interval.
    //
    // watchButton() is called during
    // scheduler POLL passes.
    tinyls::poll(watchButton);


    // Schedule the initial Serial report.
    tinyls::post(printButtonState);
}


// ============================================================
// MAIN LOOP
// ============================================================


void loop()
{
    // Continuously process scheduler tasks.
    //
    // poll() detects input changes.
    //
    // after() confirms the input state
    // after the debounce interval.
    //
    // post() reports the accepted state.
    tinyls::tick();
}
