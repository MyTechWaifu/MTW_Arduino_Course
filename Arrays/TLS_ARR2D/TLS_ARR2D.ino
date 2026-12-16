#include <MTW_TinyLoopScheduler.h>

constexpr int ROWS = 3;
constexpr int COLS = 4;

const int table[ROWS][COLS] = {
  {11, 12, 13, 14},
  {21, 22, 23, 24},
  {31, 32, 33, 34}
};

// These variables remember which element to print next.
// They are declared outside the function so their values are kept
// between calls. The first call starts at table[0][0], which is 11.
int row = 0;
int col = 0;

// This is the function the scheduler calls.
// Each call prints exactly one number from the table.
void printNextElement() {
  Serial.print(table[row][col]);

  // Advance the column after printing the current element.
  // For example, after printing 11 at [0][0], col becomes 1.
  col++;

  if (col < COLS) {
    // There are more numbers in the current row.
    // Add a space now. The next scheduled call prints the next number.
    Serial.print(' ');

    // A bare return ends this call without returning a value.
    // row and col keep their values for the next call.
    return;
  }

  // After the last column, col is 4. That tells us the row is finished.
  // End the line, reset col to 0, and move to the next row.
  // For example, after printing 14, the next position is [1][0]: 21.
  Serial.println();
  col = 0;
  row++;

  if (row == ROWS) {
    // After printing 34, row becomes 3. The valid rows are 0, 1, and 2.
    // Remove the task so the scheduler stops calling this function.
    tinyls::removeEvery(printNextElement);
  }
}

void setup() {
  // Use the same speed in Serial Monitor.
  Serial.begin(9600);

  // Initialize the scheduler before adding any tasks.
  tinyls::init();

  // Pass the function name without parentheses.
  // Schedule one call to printNextElement every 128 milliseconds.
  tinyls::every(printNextElement, 128);
}

void loop() {
  // Run one scheduler pass. If the print task is due, tick() calls it.
  // Arduino keeps calling loop(), so the scheduler can check again.
  tinyls::tick();
}
