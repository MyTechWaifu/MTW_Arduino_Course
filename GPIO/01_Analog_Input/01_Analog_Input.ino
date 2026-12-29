/*
  Arduino Course by MyTechWaifu

  Example: Analog Input
  Classic Arduino implementation

  Board:
    Arduino Nano (ATmega328P, 5V)

  Wiring:
    Connect analog pin A0 to one of the following:
      GND - approximately 0V
      3V3 - approximately 3.3V
      5V  - approximately 5V

  Only one voltage source should be connected
  to A0 at a time.

  No additional electronic components are required.
*/


// Analog input pin used to measure voltage.
const uint8_t ANALOG_PIN = A0;

// Serial communication speed in bits per second.
const uint32_t SERIAL_BAUD = 115200;

// Delay between measurements in milliseconds.
const uint16_t READ_INTERVAL_MS = 256;

// Nominal ADC reference voltage.
//
// On a classic Arduino Nano, the DEFAULT reference
// is AVCC, which is normally approximately 5V.
//
// The actual voltage may be slightly different.
const float REFERENCE_VOLTAGE = 5.0;

// The ATmega328P has a 10-bit ADC.
//
// 2^10 = 1024 possible values.
//
// The values start at zero, so the maximum
// possible ADC result is 1023.
const uint16_t ADC_MAX_VALUE = 1023;


void setup()
{
    // Start serial communication with the computer.
    //
    // Open Serial Monitor and select 115200 baud.
    Serial.begin(SERIAL_BAUD);

    // Configure A0 as an input.
    //
    // pinMode() is not required for a normal analogRead(),
    // but we use it here to explicitly show that A0
    // is configured as an input.
    pinMode(ANALOG_PIN, INPUT);

    // Select the default ADC voltage reference.
    //
    // On this board, DEFAULT uses AVCC.
    analogReference(DEFAULT);
}


void loop()
{
    // Read the analog voltage connected to A0.
    //
    // analogRead() starts an ADC conversion
    // and returns the measurement result.
    //
    // Possible values:
    //
    //    0    - approximately 0V
    //    512  - approximately half the reference voltage
    //    1023 - near the reference voltage

    uint16_t adcValue = analogRead(ANALOG_PIN);


    // Convert the ADC result into an approximate voltage.
    //
    // We divide by 1023.0 to produce a simple
    // endpoint-scaled voltage estimate.
    //
    // The decimal point is important because we want
    // floating-point division, not integer division.

    float voltage =
        (adcValue / (float)ADC_MAX_VALUE)
        * REFERENCE_VOLTAGE;


    // Print the original ADC measurement.
    Serial.print("ADC: ");
    Serial.print(adcValue);

    // Print the calculated voltage.
    Serial.print(" | Voltage: ");

    // The second argument tells Serial.print()
    // to display two digits after the decimal point.
    Serial.print(voltage, 2);

    // Print the voltage unit and finish the line.
    Serial.println(" V");


    // Wait before taking the next measurement.
    //
    // delay() blocks the normal execution of loop()
    // for the specified number of milliseconds.
    delay(READ_INTERVAL_MS);
}
