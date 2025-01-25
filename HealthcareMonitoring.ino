
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "MAX30100_PulseOximeter.h"
#include <Keypad.h>

// LCD Setup
LiquidCrystal_I2C lcd(0x27, 20, 4); // Adjust I2C address if necessary

// MAX30100 Setup
PulseOximeter pox;
#define REPORTING_PERIOD_MS 1000
uint32_t tsLastReport = 0;

// LM35 Setup
#define LM35_PIN 34 // Define the GPIO pin connected to the LM35 OUT pin
float temperature = 0.0;

// Keypad Setup
const byte ROWS = 4; // Four rows
const byte COLS = 1; // One column
char keys[ROWS][COLS] = {
  {'1'},
  {'2'},
  {'3'},
  {'4'}
};
byte rowPins[ROWS] = {9, 8, 7, 6}; // Rows connected to these GPIO pins
byte colPins[COLS] = {5};          // Column connected to this GPIO pin
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Buzzer Setup
#define BUZZER_PIN 23 // Define the GPIO pin connected to the buzzer

// Heart Rate and SpO2 variables
int heartRate = 0;
int spo2 = 0;

// Callback for beat detection
void onBeatDetected() {
  Serial.println("Beat detected!");
}

void setup() {
  Serial.begin(115200);

  // Initialize LCD
  lcd.begin();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");

  // Initialize MAX30100
  if (!pox.begin()) {
    lcd.setCursor(0, 1);
    lcd.print("MAX30100 Error!");
    while (1);
  }
  pox.setOnBeatDetectedCallback(onBeatDetected);

  // Initialize LM35
  analogReadResolution(12); // Set ADC resolution for ESP32 (0-4095)

  // Initialize Buzzer
  pinMode(BUZZER_PIN, OUTPUT);

  // Initial display message
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Healthcare System");
  delay(2000);
}

void loop() {
  // Read Temperature from LM35
  int lm35Value = analogRead(LM35_PIN);
  float voltage = lm35Value * (3.3 / 4095.0);
  temperature = voltage * 100.0; // Convert voltage to temperature in °C

  // Update MAX30100
  pox.update();
  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
    heartRate = pox.getHeartRate();
    spo2 = pox.getSpO2();
    tsLastReport = millis();
  }

  // Check Keypad Input
  char key = keypad.getKey();
  if (key) {
    Serial.print("Key Pressed: ");
    Serial.println(key);
  }

  // Display data on LCD
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature);
  lcd.print("C ");

  lcd.setCursor(0, 1);
  lcd.print("HR: ");
  lcd.print(heartRate);
  lcd.print("bpm ");
  lcd.print("SpO2: ");
  lcd.print(spo2);
  lcd.print("% ");

  // Buzzer Alert (e.g., if temperature is too high)
  if (temperature > 37.5) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(500);
    digitalWrite(BUZZER_PIN, LOW);
    delay(500);
  }

  delay(1000); // 1-second loop delay
}

























/*#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Set the LCD I2C address (usually 0x27 or 0x3F). Adjust if necessary.
LiquidCrystal_I2C lcd(0x27, 20, 4);

void setup() {
  // Initialize the LCD
  lcd.begin();       // Use begin() instead of init()
  lcd.backlight();   // Turn on the backlight

  // Display an initial message
  lcd.setCursor(0, 0); // Set cursor to the first column, first row
  lcd.print("IAE Master!");
}

void loop() {
  // Display a second message
  lcd.setCursor(0, 1); // Set cursor to the first column, second row
  lcd.print("Healthcare Project");

  delay(2000); // Wait for 2 seconds

  // Clear the screen
  lcd.clear();

  // Display a new message
  lcd.setCursor(0, 0);
  lcd.print("Display Test...");
  lcd.setCursor(0, 1);
  lcd.print("Jan 2025");

  delay(2000); // Wait for 2 seconds
} */
