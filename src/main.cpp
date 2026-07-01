#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_BME280 bme;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);


// put function declarations here:
void printSerialBMESensor(float temp, float humidity, float pressure);

void setup() {
  // Initial Serial Setup
  Serial.begin(115200);
  Serial.println("BME280 test starting...");

  // Initialize BME280 Sensor
  bool statusBME = bme.begin(0x76);  // sometimes 0x77 depending on module
  if (!statusBME) {
    Serial.println("Could not find BME280 sensor!");
    while (1);
  }

  // Initialize SSD1306 OLED Screen
  bool statusOLED =  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (!statusOLED) {
    Serial.println("OLED failed");
    while (true);
  }

  Serial.println("BME280 connected!");
}

void loop() {
  float temp = bme.readTemperature();
  float humidity = bme.readHumidity();
  float pressure = bme.readPressure() / 100.0F;

  printSerialBMESensor(temp, humidity, pressure);

  delay(3000);
}

// put function definitions here:
void printSerialBMESensor(float temp, float humidity, float pressure){
  Serial.print("Temp: ");
  Serial.print((temp * 1.8) + 32);
  Serial.println(" F");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" hPa");

  Serial.println("------------------");
}