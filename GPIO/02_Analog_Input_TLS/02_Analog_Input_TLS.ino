/*
  Arduino Course by MyTechWaifu

  Example: Analog Input
  MTW TinyLoopScheduler implementation

  Board:
    Arduino Nano (ATmega328P, 5V)

  Wiring:
    A0 -> GND, 3V3 or 5V

  Connect only one voltage source at a time.

  Required library:
    MTW TinyLoopScheduler

  https://github.com/MyTechWaifu/MTW_TinyLoopScheduler
*/


#include <MTW_TinyLoopScheduler.h>


// Analog input pin.
const uint8_t ANALOG_PIN = A0;

// Serial communication speed.
const uint32_t SERIAL_BAUD = 115200;

// Measurement interval in milliseconds.
const uint16_t READ_INTERVAL_MS = 256;

// Nominal ADC reference voltage.
const float REFERENCE_VOLTAGE = 5.0;

// Maximum value of the 10-bit ADC.
const uint16_t ADC_MAX_VALUE = 1023;


/*
  This function performs one analog measurement.

  It does not contain a loop or a delay.

  TinyLoopScheduler will call this function
  automatically every 256 milliseconds.
*/
void readAnalogInput()
{
    // Read the analog input.
    //
    // The returned value is between 0 and 1023.
    uint16_t adcValue = analogRead(ANALOG_PIN);


    // Convert the ADC result into an approximate
    // voltage using the nominal reference voltage.
    float voltage =
        (adcValue / (float)ADC_MAX_VALUE)
        * REFERENCE_VOLTAGE;


    // Print the original ADC value.
    Serial.print("ADC: ");
    Serial.print(adcValue);

    // Print the calculated voltage.
    Serial.print(" | Voltage: ");
    Serial.print(voltage, 2);
    Serial.println(" V");


    // The function ends here.
    //
    // We do not use delay().
    //
    // Control returns to the scheduler immediately,
    // allowing it to process other tasks.
}


void setup()
{
    // Initialize serial communication.
    Serial.begin(SERIAL_BAUD);

    // Configure the analog pin as an input.
    pinMode(ANALOG_PIN, INPUT);

    // Select the default reference voltage.
    analogReference(DEFAULT);


    // Initialize TinyLoopScheduler.
    //
    // This must be done before registering tasks.
    tinyls::init();


    // Register a periodic callback.
    //
    // First argument:
    //   The function that should be executed.
    //
    // Second argument:
    //   The interval in milliseconds.
    //
    // The scheduler will call readAnalogInput()
    // repeatedly, approximately every 256 ms.
    tinyls::every(
        readAnalogInput,
        READ_INTERVAL_MS
    );
}


void loop()
{
    // Allow TinyLoopScheduler to check its tasks.
    //
    // tick() should be called continuously.
    //
    // If a registered task is ready, the scheduler
    // calls its function.
    //
    // Do not put long blocking delays here.
    tinyls::tick();
}
