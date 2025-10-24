#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// --- Pin Configuration ---
#define LDR_PIN 36
#define DHTPIN 14
#define DHTTYPE DHT11
#define SDA_PIN 21
#define SCL_PIN 22

// --- OLED Display Setup ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- DHT Sensor Setup ---
DHT dht(DHTPIN, DHTTYPE);

// --- Animation Variables ---
int xPos = 0;
int xDir = 1;

// --- Setup ---
void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 with LDR + DHT + OLED");

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(10, 20);
  display.println("Initializing...");
  display.display();

  dht.begin();
  delay(1000);
}

// --- Loop ---
void loop() {
  int adcValue = analogRead(LDR_PIN);
  float voltage = (adcValue / 4095.0) * 3.3;
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Error reading DHT sensor!");
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("DHT Error!");
    display.display();
    delay(2000);
    return;
  }

  // --- Print to Serial Monitor ---
  Serial.printf("LDR ADC: %d | Voltage: %.2f V | Temp: %.1f C | Humidity: %.1f %%\n",
                adcValue, voltage, temperature, humidity);

  // --- Display on OLED ---
  display.clearDisplay();

  // Floating title animation
  display.setTextSize(1);
  display.setCursor(xPos, 0);
  display.println("Sensor Readings");

  // Update floating position
  xPos += xDir;
  if (xPos > 60 || xPos < 0) xDir = -xDir;

  // Draw divider line
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  // Display sensor data
  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print("T:");
  display.print(temperature, 1);
  display.print("C");

  display.setCursor(0, 36);
  display.print("H:");
  display.print(humidity, 0);
  display.print("%");

  display.setTextSize(1);
  display.setCursor(80, 48);
  display.print("LDR:");
  display.print(adcValue);

  display.display();

  delay(100); // Smooth animation
}
