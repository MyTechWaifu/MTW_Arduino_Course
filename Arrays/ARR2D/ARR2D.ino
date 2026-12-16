// The first dimension is the number of rows.
// The second dimension is the number of columns in each row.
constexpr int ROWS = 3;
constexpr int COLS = 4;

const int table[ROWS][COLS] = {
  {11, 12, 13, 14},  // Row 0
  {21, 22, 23, 24},  // Row 1
  {31, 32, 33, 34}   // Row 2
};

void setup() {
  // Open Serial Monitor and set it to 9600 baud.
  Serial.begin(9600);

  // The outer loop selects one row at a time: 0, 1, then 2.
  for (int row = 0; row < ROWS; row++) {
    // The inner loop visits columns 0, 1, 2, and 3 in this row.
    // When the outer loop selects a new row, col starts at 0 again.
    for (int col = 0; col < COLS; col++) {
      // Wait 128 milliseconds before printing each number.
      delay(128);

      // Read the element at the intersection of this row and column.
      // Example: table[1][2] is the second row, third column: 23.
      // Serial.print() keeps the next output on the same line.
      Serial.print(table[row][col]);

      // COLS - 1 is the index of the last column.
      // Add a space between numbers and skip it after the last number.
      if (col < COLS - 1) {
        Serial.print(' ');
      }
    }

    // All four numbers in this row are on screen.
    // End the line before the outer loop selects the next row.
    Serial.println();
  }
}

void loop() {
  // setup() prints the table once when the sketch starts.
  // This empty loop leaves the output on screen without repeating it.
}
