void setup() {
  Serial.begin(9600);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
}

void loop() {
  // Keep starting new blink sequences.
  while (true) {
    Serial.println("New sequence");

    // Each sequence starts at step 1.
    // The loop could reach step 5, but break stops it at step 4.
    for (int step = 1; step <= 5; step++) {
      if (step == 3) {
        Serial.println("Step 3: skipped");

        // Skip the blink code below and continue with step 4.
        continue;
      }

      if (step == 4) {
        Serial.println("Step 4: break");

        // Exit the inner for loop. The outer while loop continues.
        break;
      }

      // Only steps 1 and 2 reach this code.
      // Turn the LED on for 256 milliseconds, then turn it off.
      digitalWrite(LED_BUILTIN, HIGH);
      delay(256);
      digitalWrite(LED_BUILTIN, LOW);

      Serial.print("Step ");
      Serial.print(step);
      Serial.println(": blinked");

      // Wait 256 milliseconds between the two flashes.
      if (step == 1) {
        delay(256);
      }
    }

    // Wait one second before starting the next sequence.
    Serial.println("Pause: 1 second");
    delay(1000);
  }
}
