/*
  Arduino Course by MyTechWaifu

  Example: Analog Input Averaging

  MTW TinyLoopScheduler implementation:
    Two independent periodic tasks using every().

  Board:
    Arduino Nano (ATmega328P, 5V)

  Wiring:
    Connect analog pin A0 to one of the following:

      GND - approximately 0V
      3V3 - approximately 3.3V
      5V  - approximately 5V

    Connect only one voltage source at a time.

  Required library:
    MTW TinyLoopScheduler

  https://github.com/MyTechWaifu/MTW_TinyLoopScheduler

  How it works:

    Task 1:
      Reads the analog input every 10 milliseconds.
      Accumulates ADC measurements.

    Task 2:
      Runs every 500 milliseconds.
      Calculates the average ADC value.
      Converts the average value into voltage.
      Prints the results to Serial Monitor.

  No blocking delays are used.
*/


#include <MTW_TinyLoopScheduler.h>


// ============================================================
// CONFIGURATION
// ============================================================


// Analog input pin.
const uint8_t ANALOG_PIN = A0;

// Serial communication speed.
const uint32_t SERIAL_BAUD = 115200;

// Time between individual ADC measurements.
//
// 10 ms corresponds to approximately
// 100 measurements per second.
const uint16_t READ_INTERVAL_MS = 10;

// Time between Serial Monitor reports.
//
// 500 ms corresponds to two reports per second.
const uint16_t SERIAL_INTERVAL_MS = 500;

// Nominal ADC reference voltage.
//
// On a classic Arduino Nano, DEFAULT uses AVCC,
// which is normally approximately 5V.
const float REFERENCE_VOLTAGE = 5.0;

// Maximum value of the 10-bit ADC.
const uint16_t ADC_MAX_VALUE = 1023;


// ============================================================
// SHARED DATA
// ============================================================


// Sum of all ADC measurements collected
// during the current measurement window.
//
// We use a 32-bit unsigned integer because
// the sum of multiple ADC measurements can
// exceed the capacity of a 16-bit variable.
//
// For example:
//
//   50 measurements * 1023 = 51150
//
// More measurements could produce a larger sum.
uint32_t adcSum = 0;


// Number of ADC measurements collected
// during the current measurement window.
uint16_t adcCount = 0;


// ============================================================
// PERIODIC TASK 1: ANALOG INPUT
// ============================================================


/*
  Read one ADC measurement and accumulate its value.

  This function is executed approximately
  every 10 milliseconds.

  It does not calculate the average voltage.
  It does not print anything to Serial Monitor.

  Its only responsibility is data acquisition.
*/
void readAnalogInput()
{
    // Read the current analog input voltage.
    //
    // analogRead() returns a value from 0 to 1023.
    uint16_t adcValue = analogRead(ANALOG_PIN);


    // Add the new measurement to the accumulated sum.
    //
    // For example, if we read:
    //
    //   674, 675, 676
    //
    // adcSum becomes:
    //
    //   2025
    adcSum += adcValue;


    // Increase the measurement counter.
    //
    // We need this counter to calculate the average
    // using the actual number of collected samples.
    adcCount++;
}


// ============================================================
// PERIODIC TASK 2: SERIAL OUTPUT
// ============================================================


/*
  Calculate and print the average ADC measurement.

  This function is executed approximately
  every 500 milliseconds.

  It uses the measurements collected
  by readAnalogInput().
*/
void printAnalogInput()
{
    // Make sure that at least one measurement
    // has been collected.
    //
    // Division by zero must never be performed.
    if (adcCount == 0)
    {
        return;
    }


    // Copy the accumulated data into local variables.
    //
    // TinyLoopScheduler executes callbacks
    // cooperatively, not simultaneously.
    //
    // Therefore, readAnalogInput() cannot interrupt
    // this function and modify these variables.
    uint32_t sampleSum = adcSum;
    uint16_t sampleCount = adcCount;


    // Reset the shared accumulation variables.
    //
    // The next measurements will belong
    // to a new measurement window.
    adcSum = 0;
    adcCount = 0;


    // Calculate the arithmetic mean.
    //
    // Average = sum / number of measurements
    //
    // We convert one operand to float so that
    // fractional values are preserved.
    //
    // Example:
    //
    //   2026 / 3 = 675.33
    //
    // Integer division would produce only 675.
    float averageADC =
        (float)sampleSum / sampleCount;


    // Convert the average ADC value
    // into an approximate voltage.
    //
    // This is a simple endpoint-scaled estimate
    // using the nominal reference voltage.
    float voltage =
        (averageADC / ADC_MAX_VALUE)
        * REFERENCE_VOLTAGE;


    // Print the number of collected measurements.
    Serial.print("Samples: ");
    Serial.print(sampleCount);


    // Print the calculated average ADC value.
    //
    // Display two digits after the decimal point.
    Serial.print(" | ADC AVG: ");
    Serial.print(averageADC, 2);


    // Print the calculated average voltage.
    Serial.print(" | Voltage: ");
    Serial.print(voltage, 2);
    Serial.println(" V");
}


// ============================================================
// SETUP
// ============================================================


void setup()
{
    // Initialize serial communication.
    Serial.begin(SERIAL_BAUD);


    // Configure A0 as an input.
    pinMode(ANALOG_PIN, INPUT);


    // Select the default ADC reference voltage.
    analogReference(DEFAULT);


    // Initialize TinyLoopScheduler.
    //
    // Always initialize the scheduler
    // before registering its tasks.
    tinyls::init();


    // Register the analog measurement task.
    //
    // This function will collect ADC samples
    // approximately every 10 milliseconds.
    tinyls::every(
        readAnalogInput,
        READ_INTERVAL_MS
    );


    // Register the Serial Monitor task.
    //
    // This function calculates and prints
    // the average value every 500 milliseconds.
    tinyls::every(
        printAnalogInput,
        SERIAL_INTERVAL_MS
    );
}


// ============================================================
// MAIN LOOP
// ============================================================


void loop()
{
    // Continuously process scheduler tasks.
    //
    // Both periodic tasks have independent intervals.
    //
    // TinyLoopScheduler decides when
    // each function should be executed.
    tinyls::tick();
}
