

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"


// Define DHT11 sensor parameters
#define DHTPIN 7     // DHT11 data pin connected to Arduino D7
#define DHTTYPE DHT11  // DHT11 sensor type
DHT dht(DHTPIN, DHTTYPE);


// Initialize I2C LCD: set address to 0x27 and 16 columns, 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);


void setup() {
 // Initialize serial communication for debugging (optional)
 Serial.begin(9600);


 // Initialize the DHT11 sensor
 dht.begin();


 // Initialize the LCD
 lcd.init();
 lcd.backlight();


 // Display welcome message
 lcd.setCursor(0, 0);
 lcd.print("Humidity & Temp");
 lcd.setCursor(0, 1);
 lcd.print("  Monitor");
 delay(3000);
 lcd.clear();
}


void loop() {
 // Reading temperature and humidity from DHT11 sensor
 float humidity = dht.readHumidity();
 float temperature = dht.readTemperature(); // Celsius


 // Check if any reads failed; if so, display error message
 if (isnan(humidity) || isnan(temperature)) {
  lcd.setCursor(0, 0);
  lcd.print("Sensor Error  ");
  Serial.println("Failed to read from DHT sensor!");
 } else {
  // Print data to the LCD display
  lcd.setCursor(0, 1);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.print(" C ");
  
  lcd.setCursor(0, 0);
  lcd.print("Humidiy: ");
  lcd.print(humidity, 1);
  lcd.print(" % ");
  
  // Optional: print to Serial Monitor for debugging
  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.print(" °C\tHumidity: ");
  Serial.print(humidity);
  Serial.println(" %");
 }
 
 // Update the display every 2 seconds
 delay(500);
}

