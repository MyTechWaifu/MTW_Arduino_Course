void setup() {
  Serial.begin(9600);

  // The outer loop visits all three rows.
  for (int row = 1; row <= 3; row++) {
    Serial.print("Row ");
    Serial.print(row);
    Serial.print(": ");

    for (int col = 1; col <= 5; col++) {
      // Wait before printing a number or a control-flow marker.
      // This pause also applies to the iterations for col = 2 and col = 4.
      delay(128);

      if (col == 2) {
        Serial.print("[skip 2] ");

        // Skip the rest of this iteration.
        // The for loop increments col and continues with col = 3.
        continue;
      }

      if (col == 4) {
        Serial.print("[break at 4]");

        // Exit the inner loop immediately.
        // The iteration for col = 5 never starts.
        break;
      }

      // Only col = 1 and col = 3 reach the normal print.
      Serial.print(col);
      Serial.print(' ');
    }

    // After break, execution continues here.
    // The outer loop can still move on to the next row.
    Serial.println();
  }
}

void loop() {
  // setup() prints the demonstration once.
}
