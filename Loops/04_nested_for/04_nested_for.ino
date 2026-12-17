void setup() {
  // Set up the built-in LED and start with it off.
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  // Outer loop: run three groups of flashes.
  // group takes the values 1, 2, and 3.
  for (int group = 1; group <= 3; group++) {

    // Inner loop: flash the LED three times in this group.
    // Each new group starts its flash counter at 1 again.
    for (int blink = 1; blink <= 3; blink++) {
      // Turn the LED on for 200 milliseconds.
      digitalWrite(LED_BUILTIN, HIGH);
      delay(200);

      // Turn it off before the next flash.
      digitalWrite(LED_BUILTIN, LOW);

      // Use the short pause only between flashes in this group.
      // After the third flash, the outer loop handles the pause.
      if (blink < 3) {
        delay(200);
      }
    }

    // The inner loop has finished all three flashes.
    // Wait two seconds if another group is coming.
    if (group < 3) {
      delay(2000);
    }
  }
}

void loop() {
  // Press Reset to run the three groups again.
}
