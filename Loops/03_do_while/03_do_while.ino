// One call turns the LED on, waits, turns it off, and waits again.
void blinkOnce() {
  digitalWrite(LED_BUILTIN, HIGH);  // Turn the built-in LED on.
  delay(2000);                    // Leave it on for 2 seconds.

  digitalWrite(LED_BUILTIN, LOW);   // Turn the built-in LED off.
  delay(2000);                    // Leave it off for 2 seconds.
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);     // Configure the LED pin as an output.
  digitalWrite(LED_BUILTIN, LOW);   // Start with the LED off.

  // Use the same starting value as in the second while demonstration.
  int i = 3;

  do {
    // A do...while loop runs the body before checking the condition.
    // So the first blink happens even though i already starts at 3.
    blinkOnce();

    // Add 1 after the blink. The counter now goes from 3 to 4.
    i++;

    // Now check whether 4 is less than 3. It is false, so the loop ends.
    // The semicolon after the closing parenthesis is required.
  } while (i < 3);
}

void loop() {
  // The demonstration runs once in setup() after a reset.
}
