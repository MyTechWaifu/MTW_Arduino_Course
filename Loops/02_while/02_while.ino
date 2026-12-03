// One call gives us one blink and a pause before the next one.
void blinkOnce() {
  digitalWrite(LED_BUILTIN, HIGH);  // Turn the built-in LED on.
  delay(2000);                    // Leave it on for 2 seconds.

  digitalWrite(LED_BUILTIN, LOW);   // Turn the built-in LED off.
  delay(2000);                    // Leave it off for 2 seconds.
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);     // Configure the LED pin as an output.
  digitalWrite(LED_BUILTIN, LOW);   // Start with the LED off.

  // Start the counter before entering the while loop.
  int i = 0;

  // Check i < 3 before running the body, even on the first pass.
  // If the condition is true, run the lines inside the braces.
  while (i < 3) {
    blinkOnce();  // Blink once using the current value of i.

    // Move the counter toward 3 so the loop can end.
    // Without this line, i would stay at 0 and the LED would keep blinking.
    i++;
  }

  // With a starting value of 0, the LED blinks at i = 0, 1, and 2.
  // Try starting at 3: the very first check fails, so the LED never blinks.
}

void loop() {
  // The demonstration runs once in setup() after a reset.
}
