// Define a new structure type called LedConfig.
// A structure groups related variables under one name.
struct LedConfig {
  uint8_t pin;            // LED pin number
  unsigned long onTime;   // LED ON duration in milliseconds
  unsigned long offTime;  // LED OFF duration in milliseconds
};

// Create a variable of the LedConfig type.
// The values follow the same order as the structure fields.
LedConfig led = {
  LED_BUILTIN,
  128,
  1152
};

void setup() {
  Serial.begin(9600);

  // Use the dot operator to access a structure field.
  // Read the pin number stored inside the structure.
  pinMode(led.pin, OUTPUT);
  digitalWrite(led.pin, LOW);
}

void loop() {
  // Read and display the current timing parameters.
  Serial.print("ON: ");
  Serial.print(led.onTime);
  Serial.print(" ms | OFF: ");
  Serial.print(led.offTime);
  Serial.println(" ms");

  // Turn the LED on.
  // Read the ON duration from the structure.
  digitalWrite(led.pin, HIGH);
  delay(led.onTime);

  // Turn the LED off.
  // Read the OFF duration from the structure.
  digitalWrite(led.pin, LOW);
  delay(led.offTime);

  // Modify the values stored inside the structure.
  // Increase ON time and decrease OFF time by 128 ms.
  led.onTime += 128;
  led.offTime -= 128;

  // Restore the initial values after the last mode.
  // The next iteration will start with the shortest pulse.
  if (led.onTime > 1152) {
    led.onTime = 128;
    led.offTime = 1152;
  }
}
