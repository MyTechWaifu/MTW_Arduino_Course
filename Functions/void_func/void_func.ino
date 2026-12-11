// This function changes the LED once: OFF becomes ON, and ON becomes OFF.
// "void" means the function does not return a value.
// The empty parentheses mean it takes no parameters.
void blink() {
  // false means OFF, and true means ON.
  // "static" lets this variable remember its value between calls.
  // It starts at false and keeps the last state after blink() finishes.
  static bool ledStatus = false;

  // The ! operator flips a Boolean value:
  // false becomes true, and true becomes false.
  ledStatus = !ledStatus;

  // The ? : operator chooses HIGH when ledStatus is true,
  // or LOW when ledStatus is false.
  digitalWrite(LED_BUILTIN, ledStatus ? HIGH : LOW);
}

// "ms" is a parameter. It receives the number of milliseconds to wait.
// "unsigned long" is the type of ms. The return type is still void.
void waitMs(unsigned long ms) {
  // Pass the value we received to Arduino's delay() function.
  delay(ms);
}

void setup() {
  // Set the built-in LED pin to output so we can control it.
  pinMode(LED_BUILTIN, OUTPUT);

  // Start with the physical LED off, matching ledStatus = false.
  digitalWrite(LED_BUILTIN, LOW);
}

void loop() {
  // First pass: turn the LED on. Second pass: turn it off.
  blink();

  // 2000 is the argument. Inside waitMs(), the parameter ms receives it.
  // This pauses execution here for 2,000 milliseconds (2 seconds).
  waitMs(2000);

  // Arduino calls loop() again, so the LED changes state once more.
}
