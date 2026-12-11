#include <MTW_TinyLoopScheduler.h>

// A function registered with TinyLoopScheduler takes no parameters
// and returns no value. That makes void blink() a valid callback.
void blink() {
  // Remember whether the LED was on or off after the previous call.
  static bool ledStatus = false;

  // Change the LED state once, then return to the scheduler.
  ledStatus = !ledStatus;
  digitalWrite(LED_BUILTIN, ledStatus ? HIGH : LOW);
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  // Initialize the scheduler once, before registering any tasks.
  tinyls::init();

  // First argument: blink is the function the scheduler should call.
  // Writing blink() here would call the function immediately.
  // Second argument: 2000 is the period in milliseconds.
  tinyls::every(blink, 2000);
}

void loop() {
  // Run one scheduler pass. If the blink task is due, tick() calls it.
  // Arduino keeps calling loop(), so the scheduler keeps checking.
  tinyls::tick();
}
