/*
 * Arduino Temperature Sensor Reader for HWMonitor
 * ================================================
 * 
 * This Arduino sketch reads temperature data from multiple DS18B20 temperature sensors
 * connected to different analog pins and transmits the readings via serial communication.
 * 
 * Hardware Requirements:
 *   - Arduino board (Uno, Nano, Mega, etc.)
 *   - 4x DS18B20 temperature sensors
 *   - 4x 4.7kΩ pull-up resistors (one for each sensor)
 *   - USB cable for serial communication
 * 
 * Pin Configuration:
 *   - A0: Air Intake temperature sensor
 *   - A1: Radiator temperature sensor
 *   - A2: Case temperature sensor
 *   - A3: Power Supply temperature sensor
 * 
 * Required Libraries:
 *   - OneWire: For Dallas 1-Wire protocol communication
 *   - DallasTemperature: For DS18B20 temperature sensor handling
 * 
 * Serial Communication:
 *   - Baud Rate: 9600
 *   - Format: Tab-separated values with labels
 *   - Example: "AirIn:25.50\tAirRadiator:30.25\tAirCase:28.75\tAirPowerSupply:32.00"
 * 
 * Installation:
 *   1. Install OneWire library: Tools > Manage Libraries > Search "OneWire"
 *   2. Install DallasTemperature library: Tools > Manage Libraries > Search "DallasTemperature"
 *   3. Connect DS18B20 sensors with pull-up resistors to pins A0-A3
 *   4. Upload this sketch to your Arduino
 * 
 * Author: Hardware Monitoring Team
 * License: MIT
 */

#include <OneWire.h>
#include <DallasTemperature.h>

// Number of temperature sensors to monitor
#define ONE_WIRE_BUS_COUNT 4

// Pin assignments for temperature sensors
// Each sensor is connected to a different analog pin
int oneWirePins[ONE_WIRE_BUS_COUNT] = {A0, A1, A2, A3};

// Arrays to hold OneWire and DallasTemperature objects for each sensor
OneWire* oneWire[ONE_WIRE_BUS_COUNT];
DallasTemperature* sensors[ONE_WIRE_BUS_COUNT];

/**
 * Setup function - Runs once when Arduino starts or resets
 * Initializes serial communication and temperature sensors
 */
void setup() {
  // Initialize serial communication at 9600 baud rate
  // This matches the baud rate expected by the Python monitoring script
  Serial.begin(9600);
  
  // Initialize each temperature sensor
  for (int i = 0; i < ONE_WIRE_BUS_COUNT; i++) {
    // Create OneWire instance for each pin
    oneWire[i] = new OneWire(oneWirePins[i]);
    
    // Create DallasTemperature instance for each OneWire bus
    sensors[i] = new DallasTemperature(oneWire[i]);
    
    // Initialize the sensor and start communication
    sensors[i]->begin();
  }
}

/**
 * Main loop function - Runs continuously after setup()
 * Reads temperatures from all sensors and transmits via serial
 */
void loop() {
  // Step 1: Request temperature readings from all sensors
  // This initiates the temperature conversion process for each sensor
  for (int i = 0; i < ONE_WIRE_BUS_COUNT; i++) {
    sensors[i]->requestTemperatures();
  }

  // Step 2: Read and transmit temperature data from each sensor
  for (int i = 0; i < ONE_WIRE_BUS_COUNT; i++) {
    // Get temperature in Celsius from the first sensor on this bus (index 0)
    float temp = sensors[i]->getTempCByIndex(0);
    
    // Send data with descriptive labels based on sensor position
    // These labels correspond to physical locations being monitored
    if (i == 0) {
      Serial.print("AirIn:");  // Air intake temperature
    } else if (i == 1) {
      Serial.print("AirRadiator:");  // Radiator temperature
    } else if (i == 2) {
      Serial.print("AirCase:");  // Case temperature
    } else if (i == 3) {
      Serial.print("AirPowerSupply:");  // Power supply temperature
    }
    
    // Print the temperature value
    Serial.print(temp);
    
    // Format output: use tabs between values, newline after last value
    if (i != ONE_WIRE_BUS_COUNT - 1) {
      Serial.print("\t");  // Tab separator between values
    } else {
      Serial.println();  // Newline after the last value
    }
  }

  // Wait 1 second (1000 milliseconds) before next reading cycle
  // This prevents overwhelming the serial connection and provides reasonable update rate
  delay(1000);
}
