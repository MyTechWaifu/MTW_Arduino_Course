// STEP_COUNT is the number of elements in the array.
constexpr int STEP_COUNT = 3;

// Each element stores one delay in milliseconds.
// In this declaration, [STEP_COUNT] sets the size of the array.
// const means these values stay fixed while the sketch runs.
const unsigned long delaysMs[STEP_COUNT] = {500, 1000, 2000};

void setup() {
  // Configure the built-in LED pin so the sketch can control it.
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);
}

void loop() {
  // i is the index of the element we want to read.
  // It starts at 0, and i++ adds 1 after each pass.
  // With 3 elements, the valid indices are 0, 1, and 2.
  // The condition i < STEP_COUNT stops the loop before index 3.
  for (int i = 0; i < STEP_COUNT; i++) {
    // Read the current element and copy its value into pauseMs.
    // When i is 0, pauseMs is 500.
    // When i is 1, pauseMs is 1000.
    // When i is 2, pauseMs is 2000.
    unsigned long pauseMs = delaysMs[i];

    // Turn the LED on and keep it on for the selected time.
    digitalWrite(LED_BUILTIN, HIGH);
    delay(pauseMs);

    // Turn the LED off and use the same delay again.
    // On the first pass, this gives us 500 ms on and 500 ms off.
    digitalWrite(LED_BUILTIN, LOW);
    delay(pauseMs);
  }

  // When loop() finishes, Arduino calls it again.
  // The for loop starts over with i = 0.
}
