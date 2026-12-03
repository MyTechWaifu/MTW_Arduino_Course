// Calling blinkOnce() runs these four lines from top to bottom.
void blinkOnce() {
  digitalWrite(LED_BUILTIN, HIGH);  // Turn the built-in LED on.
  delay(2000);                    // Wait 2,000 milliseconds (2 seconds).

  digitalWrite(LED_BUILTIN, LOW);   // Turn the built-in LED off.
  delay(2000);                    // Keep the LED off for another 2 seconds.
}

void setup() {
  // Configure the built-in LED pin so the sketch can control it.
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);   // Start with the LED off.

  // A for loop has three parts inside the parentheses:
  //   int i = 0  -> Create a counter named i and start it at 0.
  //   i < 3      -> Before each pass, check whether i is less than 3.
  //   i++        -> After each pass, add 1 to i.
  for (int i = 0; i < 3; i++) {
    // The body runs when i is 0, 1, and 2.
    // Each pass through the body produces one blink.
    blinkOnce();
  }

  // After the third blink, i becomes 3.
  // Since 3 is not less than 3, the loop ends.
}

void loop() {
  // Arduino keeps calling loop(), but it is empty.
  // Press Reset to run setup() and see the three blinks again.
}
