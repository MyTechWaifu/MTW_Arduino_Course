// Define a structure that describes one LED blink mode.
struct LedConfig {
  uint8_t pin;            // LED pin number
  unsigned long onTime;   // LED ON duration in milliseconds
  unsigned long offTime;  // LED OFF duration in milliseconds
};

// Number of structures in the array.
constexpr int MODE_COUNT = 3;

// Create an array of LedConfig structures.
//
// Each element contains a complete set of LED parameters.
// All structures use the same physical LED,
// but their timing parameters are different.
const LedConfig modes[MODE_COUNT] = {
  {LED_BUILTIN, 256, 256},
  {LED_BUILTIN, 512, 1024},
  {LED_BUILTIN, 1024, 512}
};

void setup() {
  Serial.begin(9600);

  // All structures use the same built-in LED.
  // Read the pin number from the first structure.
  pinMode(modes[0].pin, OUTPUT);
  digitalWrite(modes[0].pin, LOW);
}

void loop() {
  // Outer loop: select a structure from the array.
  // The valid array indices are 0, 1, and 2.
  for (int mode = 0; mode < MODE_COUNT; mode++) {

    // Display the index of the selected structure.
    Serial.print("Mode: ");
    Serial.println(mode);

    // Read and display its timing parameters.
    Serial.print("ON: ");
    Serial.print(modes[mode].onTime);
    Serial.println(" ms");

    Serial.print("OFF: ");
    Serial.print(modes[mode].offTime);
    Serial.println(" ms");

    // Inner loop: blink three times using the selected mode.
    // The mode index remains unchanged during these blinks.
    for (int blink = 0; blink < 3; blink++) {

      // First, the array index selects a structure.
      // Then the dot operator selects a field inside it.
      digitalWrite(modes[mode].pin, HIGH);
      delay(modes[mode].onTime);

      digitalWrite(modes[mode].pin, LOW);
      delay(modes[mode].offTime);
    }

    // The inner loop has finished.
    // The outer loop now selects the next structure.
  }

  // Arduino calls loop() again after all modes are complete.
  // The sequence starts again from mode 0.
}
