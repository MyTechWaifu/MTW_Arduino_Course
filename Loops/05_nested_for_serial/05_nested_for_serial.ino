void setup() {
  Serial.begin(9600);

  // Outer loop: choose row 1, then row 2, then row 3.
  for (int row = 1; row <= 3; row++) {
    Serial.print("Row ");
    Serial.print(row);
    Serial.print(": ");

    // Inner loop: print five numbers in the current row.
    // col starts at 1 each time a new row begins.
    for (int col = 1; col <= 5; col++) {
      // Wait 128 milliseconds before printing this number.
      delay(128);
      Serial.print(col);

      // Add a space only if another number follows on this line.
      if (col < 5) {
        Serial.print(' ');
      }
    }

    // End the line after all five numbers have been printed.
    Serial.println();
  }
}

void loop() {
  // setup() prints all three rows once.
}
