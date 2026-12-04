#include <Wire.h>
#include <LiquidCrystal_I2C.h>

constexpr uint8_t SOIL_PIN = 34;
constexpr uint8_t RELAY_PIN = 26;
constexpr uint8_t PUMP_LED_PIN = 25;
constexpr uint8_t DRY_LED_PIN = 27;
constexpr int DRY_RAW = 4095;
constexpr int WET_RAW = 0;
constexpr int PUMP_ON_BELOW = 30;
constexpr int PUMP_OFF_ABOVE = 40;

LiquidCrystal_I2C lcd(0x27, 16, 2);
bool pumpOn = false;
unsigned long lastUpdate = 0;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(PUMP_LED_PIN, OUTPUT);
  pinMode(DRY_LED_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  digitalWrite(PUMP_LED_PIN, LOW);
  digitalWrite(DRY_LED_PIN, LOW);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Soil monitor");
  lcd.setCursor(0, 1);
  lcd.print("Prototype");
}

void loop() {
  if (millis() - lastUpdate < 1000) return;
  lastUpdate = millis();

  const int raw = analogRead(SOIL_PIN);
  const int moisture = constrain(map(raw, DRY_RAW, WET_RAW, 0, 100), 0, 100);
  const bool soilIsDry = moisture < PUMP_ON_BELOW;

  if (!pumpOn && soilIsDry) pumpOn = true;
  if (pumpOn && moisture >= PUMP_OFF_ABOVE) pumpOn = false;

  digitalWrite(RELAY_PIN, pumpOn ? HIGH : LOW);
  digitalWrite(PUMP_LED_PIN, pumpOn ? HIGH : LOW);
  digitalWrite(DRY_LED_PIN, soilIsDry ? HIGH : LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Moisture: ");
  lcd.print(moisture);
  lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("Pump: ");
  lcd.print(pumpOn ? "ON" : "OFF");

  Serial.printf(
    "{\"moisture\":%d,\"raw\":%d,\"pumpOn\":%s,\"temperature\":null}\n",
    moisture,
    raw,
    pumpOn ? "true" : "false"
  );
}