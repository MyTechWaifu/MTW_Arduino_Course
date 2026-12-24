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
  128,
  1152
};

// Declare both callback functions.
// Each function will schedule the other one.
void ledOn();
void ledOff();

// Start the ON phase.
void ledOn() {
  // Invert the current LED state.
  // false becomes true.
  led.state = !led.state;

  // Apply the new state to the output pin.
  digitalWrite(led.pin, led.state);

  // Schedule ledOff() after the current ON duration.
  tinyls::after(ledOff, led.onTime);
}

// Start the OFF phase.
void ledOff() {
  // Invert the current LED state.
  // true becomes false.
  led.state = !led.state;

  // Apply the new state to the output pin.
  digitalWrite(led.pin, led.state);

  // Schedule ledOn() using the current OFF duration.
  // The scheduler stores the delay for this callback.
  tinyls::after(ledOn, led.offTime);

  // Prepare the timing parameters for the next blink cycle.
  // Increase ON time and decrease OFF time by 128 ms.
  led.onTime += 128;
  led.offTime -= 128;

  // Restore the initial values after the last mode.
  if (led.onTime > 1152) {
    led.onTime = 128;
    led.offTime = 1152;
  }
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

  // Schedule independent status reporting every second.
  tinyls::every(printStatus, 1000);

  // Start the first ON phase immediately.
  // The following phases will be scheduled using after().
  ledOn();
}

void loop() {
  // Let the scheduler execute scheduled callbacks.
  // Both LED control and status reporting are non-blocking.
  tinyls::tick();
}
