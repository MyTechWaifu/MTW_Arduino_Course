#include <MTW_TinyLoopScheduler.h>

// Define a structure that stores LED parameters
// and its current state.
struct LedConfig {
  uint8_t pin;            // LED pin number
  bool state;             // Current LED state
  unsigned long onTime;   // LED ON duration in milliseconds
  unsigned long offTime;  // LED OFF duration in milliseconds
};

// Create and initialize the LED structure.
LedConfig led = {
  LED_BUILTIN,
  false,
  256,
  1024
};

// Turn the LED off.
void ledOff() {
  // Update the state stored inside the structure.
  led.state = false;

  // Apply the new state to the output pin.
  digitalWrite(led.pin, led.state);
}

// Turn the LED on.
void ledOn() {
  // Update the state stored inside the structure.
  led.state = true;

  // Apply the new state to the output pin.
  digitalWrite(led.pin, led.state);

  // Schedule ledOff() to run once after onTime.
  // The after() function does not block the program.
  tinyls::after(ledOff, led.onTime);
}

// Display the current LED state.
void printStatus() {
  Serial.print("LED: ");

  // Read the state stored inside the structure.
  if (led.state) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }
}

void setup() {
  Serial.begin(9600);

  // Configure the LED using the structure fields.
  pinMode(led.pin, OUTPUT);
  digitalWrite(led.pin, led.state);

  // Initialize TinyLoopScheduler.
  tinyls::init();

  // A complete blink cycle consists of ON and OFF durations.
  // Schedule ledOn() to run every 1280 milliseconds.
  tinyls::every(ledOn, led.onTime + led.offTime);

  // Schedule status reporting every 1000 milliseconds.
  // This task runs independently of the LED blink cycle.
  tinyls::every(printStatus, 1000);

  // Start the first blink immediately.
  ledOn();
}

void loop() {
  // Let the scheduler execute scheduled callbacks.
  // No blocking delay() is needed.
  tinyls::tick();
}
