// "bool" is the return type: this function gives back true or false.
// It still takes no parameters, because it keeps track of the LED itself.
bool blink() {
  // Start at OFF and remember the state between calls.
  static bool ledStatus = false;

  // Flip the stored state, then apply it to the physical LED.
  ledStatus = !ledStatus;
  digitalWrite(LED_BUILTIN, ledStatus ? HIGH : LOW);

  // End this call and give the NEW state back to the caller.
  // true means we just turned the LED on. false means we turned it off.
  return ledStatus;
}

// This function receives a Boolean value in the parameter named status.
// Its job is to print a message, so its return type is void.
void printLedStatus(bool status) {
  // Choose a message based on the value passed by the caller.
  Serial.println(status ? "LED ON" : "LED OFF");
}

// Receive a delay in milliseconds and pass it to Arduino's delay().
void waitMs(unsigned long ms) {
  delay(ms);
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  // Start serial communication. Set Serial Monitor to the same baud rate.
  Serial.begin(9600);
}

void loop() {
  // First, run blink() and let it change the LED.
  // Then store the returned value in a new variable named status.
  bool status = blink();

  // Pass the value stored in status to the printing function.
  // Here, status is the argument at the call site.
  printLedStatus(status);

  // Wait 2 seconds before the next pass through loop().
  waitMs(2000);
}
