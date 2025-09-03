/*
  ReadAnalogVoltage and Display Temperature on LCD with Relay Control
  Reads an analog input from LM35 sensor, converts it to temperature,
  displays the result on an LCD screen, and controls a relay if temp > 37°C.
*/

#include <Wire.h>
#include <LiquidCrystal.h>

// Initialize the LCD with pin connections
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// Define pin for relay
const int relayPin = 7;

void setup() {
  // Initialize serial communication
  Serial.begin(9600);

  // Set up relay pin as output
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); // Keep relay off at startup

  // Initialize the LCD
  lcd.begin(16, 2);
  lcd.print("LM35 Temp Sensor");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Read the analog input from LM35 sensor
  int sensorValue = analogRead(A0);

  // Convert analog reading to voltage (0 - 5V)
  float voltage = sensorValue * (5.0 / 1023.0);

  // Convert voltage to temperature (LM35 outputs 10mV per °C)
  float temperature = voltage * 100.0;

  // Print values to Serial Monitor
  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.print(" V, Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  // Display temperature on LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature, 1); // One decimal point
  lcd.print(" C");

  // Check if temperature exceeds 37°C
  if (temperature > 37.0) {
    digitalWrite(relayPin, HIGH); // Turn relay ON
    lcd.setCursor(0, 1);
    lcd.print("Relay: ON ");
  } else {
    digitalWrite(relayPin, LOW); // Turn relay OFF
    lcd.setCursor(0, 1);
    lcd.print("Relay: OFF");
  }

  // Wait for 2 seconds before next reading
  delay(2000);
}
