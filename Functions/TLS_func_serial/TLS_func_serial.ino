#include <MTW_TinyLoopScheduler.h>

// Both callbacks need this value: blink() updates it,
// and printLedStatus() reads it.
// It is declared outside both functions so they can share it.
bool ledStatus = false;

// The scheduler calls this function with no arguments,
// so it reads the LED state from the shared variable.
void printLedStatus() {
  Serial.println(ledStatus ? "LED ON" : "LED OFF");
}

void blink() {
  // First update the stored state, then change the physical LED.
  ledStatus = !ledStatus;
  digitalWrite(LED_BUILTIN, ledStatus ? HIGH : LOW);

  // Queue one call to printLedStatus().
  // Pass the function name without parentheses.
  // The scheduler calls it in its POSTED phase after blink() returns.
  tinyls::post(printLedStatus);
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  // Open Serial Monitor at 9600 baud to watch the status messages.
  Serial.begin(9600);

  // Initialize the scheduler, then register the repeating blink task.
  tinyls::init();
  tinyls::every(blink, 2000);
}

void loop() {
  // tick() handles both scheduled work and queued calls.
  // When blink() is due, it changes the LED and queues the print task.
  tinyls::tick();
}
