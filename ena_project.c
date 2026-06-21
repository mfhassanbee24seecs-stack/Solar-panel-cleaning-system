#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Adjust I2C address if needed
const int waterSensorPin = A2;
const int voltageSensorPin = A0;
const int pumpRelayPin = 3;
const float shuntResistance = 330.0;

void setup() {
  pinMode(waterSensorPin, INPUT);
  pinMode(pumpRelayPin, OUTPUT);
  digitalWrite(pumpRelayPin, HIGH);
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
  lcd.setCursor(0, 0);
  lcd.print("System Starting");
  delay(1500);
  lcd.clear();
}

void loop() {
  bool waterOK = analogRead(waterSensorPin);
  int waterlvl=analogRead(waterSensorPin);
  int adc = analogRead(voltageSensorPin);
  float shuntVoltage = adc / 100.0;
  float current = (shuntVoltage / shuntResistance) * 1000.0;
  float power = shuntVoltage * (current / 1000.0) * 1000.0;

  Serial.print("ADC Reading: ");
  Serial.println(adc);
  Serial.print("Water level: ");
  Serial.println(analogRead(waterSensorPin));
  Serial.print("Voltage: ");
  Serial.println(shuntVoltage);

  lcd.setCursor(0, 0);

  if (analogRead(waterSensorPin)>0&&shuntVoltage < 1.5) {
    digitalWrite(pumpRelayPin, HIGH);
    lcd.print("Status: Pump ON ");
  } else {
    digitalWrite(pumpRelayPin, LOW);
    if (analogRead(waterSensorPin)==0)
      lcd.print("Status: No Water");
    else if (adc >= 150)
      lcd.print("Status: High Volt");
  }

  lcd.setCursor(0, 1);
  lcd.print("I:");
  lcd.print(current, 1);
  lcd.print("mA V:");
  lcd.print(shuntVoltage, 2);
  delay(500);
}