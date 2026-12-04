#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int SOIL_PIN = 34;   // Potentiometer simulates soil moisture
const int RELAY_PIN = 26;
const int GREEN_LED = 25;
const int RED_LED = 27;

// Potentiometer direction: low ADC = dry, high ADC = wet
const int DRY_THRESHOLD = 35;
const int WET_THRESHOLD = 55;

bool pumpOn = false;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  pinMode(SOIL_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  // Wokwi relay module is treated as active-HIGH
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART AGRI");
  lcd.setCursor(0, 1);
  lcd.print("ESP32 IRRIGATION");
  delay(1800);
  lcd.clear();
}

void loop() {
  int raw = analogRead(SOIL_PIN);

  // Simulation mapping: ADC 0 = dry (0%), ADC 4095 = wet (100%)
  int moisture = map(raw, 0, 4095, 0, 100);
  moisture = constrain(moisture, 0, 100);

  // Hysteresis prevents rapid relay switching around one threshold
  if (moisture <= DRY_THRESHOLD) {
    pumpOn = true;
  } else if (moisture >= WET_THRESHOLD) {
    pumpOn = false;
  }

  digitalWrite(RELAY_PIN, pumpOn ? HIGH : LOW);
  digitalWrite(GREEN_LED, pumpOn ? HIGH : LOW);
  digitalWrite(RED_LED, moisture <= DRY_THRESHOLD ? HIGH : LOW);

  lcd.setCursor(0, 0);
  lcd.print("Moisture: ");
  if (moisture < 100) lcd.print(" ");
  if (moisture < 10) lcd.print(" ");
  lcd.print(moisture);
  lcd.print("%  ");

  lcd.setCursor(0, 1);
  if (pumpOn) {
    lcd.print("IRRIGATION: ON ");
  } else {
    lcd.print("IRRIGATION: OFF");
  }

  Serial.print("Raw ADC: ");
  Serial.print(raw);
  Serial.print(" | Soil moisture: ");
  Serial.print(moisture);
  Serial.print("% | Pump: ");
  Serial.println(pumpOn ? "ON" : "OFF");

  if (moisture <= DRY_THRESHOLD) {
    Serial.println("Advisory: Soil is dry. Irrigation required.");
  } else if (moisture < WET_THRESHOLD) {
    Serial.println("Advisory: Soil moisture is moderate.");
  } else {
    Serial.println("Advisory: Soil is sufficiently wet.");
  }

  delay(700);
}
