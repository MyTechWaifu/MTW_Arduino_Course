/*
  Arduino Course by MyTechWaifu

  Example: Internal Pull-up and Debouncing

  MTW TinyLoopScheduler implementation:

    postISR() - Deferred hardware interrupt processing
    after()   - Delayed button state confirmation
    post()    - Independent Serial output

  Board:
    Arduino Nano (ATmega328P, 5V)

  Wiring:

    D2 ------ Button ------ GND

  Alternatively, use a Dupont wire instead
  of a physical button.

  INPUT_PULLUP logic:

    HIGH - Button released
    LOW  - Button pressed

  The built-in LED follows the confirmed button state.

  No blocking delays.
  No direct millis() calls.
  No continuous polling.
*/


// Enable the required scheduler subsystems.
#define TLS_ISR      TLS_ENABLE
#define TLS_DELAYED  TLS_ENABLE
#define TLS_POSTED   TLS_ENABLE

#include <MTW_TinyLoopScheduler.h>


// ============================================================
// CONFIGURATION
// ============================================================


// Digital pin connected to the button.
//
// On a classic Arduino Nano, D2 supports
// an external hardware interrupt.
const uint8_t BUTTON_PIN = 2;


// Serial communication speed.
const uint32_t SERIAL_BAUD = 115200;


// Debounce waiting interval in milliseconds.
//
// After detecting a possible button event,
// we wait 50 milliseconds before reading
// and confirming the button state.
const uint16_t DEBOUNCE_MS = 50;


// ============================================================
// SHARED DATA
// ============================================================


// Last accepted button state.
//
// HIGH - Released
// LOW  - Pressed
//
// This variable is not updated immediately
// when a hardware interrupt occurs.
//
// It is updated only after the delayed confirmation,
// except for the initial state during setup().
uint8_t stableButtonState = HIGH;


// Indicates whether a delayed confirmation
// task has already been scheduled.
//
// false - No confirmation task is pending.
// true  - A confirmation task is pending.
//
// This prevents contact bounce from creating
// multiple delayed tasks.
bool debouncePending = false;


// ============================================================
// POSTED TASK: SERIAL OUTPUT
// ============================================================


/*
  Print the confirmed button state.

  This function is executed as a separate
  one-shot POSTED callback.

  It does not:

    Read the physical input.
    Perform debouncing.
    Control the LED.

  Its only responsibility is Serial output.
*/
void printButtonState()
{
    // INPUT_PULLUP uses active-low logic.
    //
    // LOW means that the button is pressed.
    // HIGH means that the button is released.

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
  Confirm the button state after the debounce interval.

  TinyLoopScheduler executes this function
  once, approximately 50 milliseconds
  after it has been scheduled.

  We do not need to check millis() or tinyls::now.

  The scheduler handles the waiting interval.
*/
void confirmButtonState()
{
    // Read the actual electrical state of the button.
    uint8_t currentState = digitalRead(BUTTON_PIN);


    // Check whether the current state differs
    // from the previously accepted state.
    //
    // If the state is unchanged, the detected event
    // may have been a short disturbance or bounce.
    if (currentState != stableButtonState)
    {
        // Accept the new button state.
        stableButtonState = currentState;


        // Update the built-in LED.
        //
        // INPUT_PULLUP uses inverted logic:
        //
        // Button LOW  -> LED HIGH
        // Button HIGH -> LED LOW
        digitalWrite(
            LED_BUILTIN,
            stableButtonState == LOW ? HIGH : LOW
        );


        // Schedule a separate Serial output task.
        //
        // The confirmation callback does not perform
        // Serial communication directly.
        tinyls::post(printButtonState);
    }


    // The delayed confirmation has finished.
    //
    // Allow the next button event to schedule
    // another confirmation task.
    debouncePending = false;


    // after() creates a one-shot callback.
    //
    // We do not need to remove this task manually.
}


// ============================================================
// DEFERRED ISR CALLBACK
// ============================================================


/*
  Schedule a delayed button state confirmation.

  This function is requested by postISR().

  IMPORTANT:

    It executes in normal scheduler context,
    not inside the hardware ISR.

    Therefore, it can safely use ordinary
    TinyLoopScheduler functions.
*/
void startDebounce()
{
    // Check whether a confirmation task
    // has already been scheduled.
    //
    // A mechanical button can generate several
    // hardware interrupts during one physical press.
    //
    // We do not want every interrupt to create
    // a separate delayed task.
    if (debouncePending)
    {
        return;
    }


    // Read the current button state.
    //
    // The signal may already have returned
    // to its previously accepted state.
    uint8_t currentState = digitalRead(BUTTON_PIN);


    // If there is no actual state difference,
    // no confirmation is necessary.
    if (currentState == stableButtonState)
    {
        return;
    }


    // Mark the confirmation task as pending.
    debouncePending = true;


    // Schedule a one-shot callback.
    //
    // First argument:
    //   The function that should be executed.
    //
    // Second argument:
    //   The waiting interval in milliseconds.
    //
    // The scheduler will call confirmButtonState()
    // approximately 50 milliseconds later.
    //
    // Execution is not blocked during this interval.
    tinyls::after(
        confirmButtonState,
        DEBOUNCE_MS
    );
}


// ============================================================
// HARDWARE INTERRUPT
// ============================================================


/*
  Hardware interrupt service routine.

  This function executes whenever the electrical
  signal on D2 changes.

  A hardware ISR should remain as short as possible.
*/
void onButtonInterrupt()
{
    // Request deferred button processing.
    //
    // postISR() does not execute startDebounce()
    // directly inside this interrupt.
    //
    // TinyLoopScheduler executes the requested
    // callback later from its main context.
    tinyls::postISR(startDebounce);
}


// ============================================================
// SETUP
// ============================================================


void setup()
{
    // Initialize serial communication.
    Serial.begin(SERIAL_BAUD);


    // Configure the button input with
    // its internal pull-up resistor enabled.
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


    // Initialize TinyLoopScheduler before
    // registering tasks or enabling interrupts.
    tinyls::init();


    // Schedule the initial Serial report.
    tinyls::post(printButtonState);


    // Configure the external hardware interrupt.
    //
    // CHANGE detects both transitions:
    //
    // HIGH -> LOW: Possible button press.
    // LOW -> HIGH: Possible button release.
    //
    // This allows us to filter both events.
    attachInterrupt(
        digitalPinToInterrupt(BUTTON_PIN),
        onButtonInterrupt,
        CHANGE
    );


    // Check for a possible state change
    // during initialization.
    startDebounce();
}


// ============================================================
// MAIN LOOP
// ============================================================


void loop()
{
    // Continuously process scheduler tasks.
    //
    // The hardware interrupt detects events.
    //
    // after() handles delayed confirmation.
    //
    // post() handles independent Serial output.
    tinyls::tick();
}
