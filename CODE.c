#define BLYNK_TEMPLATE_ID "TMPL36tYOZ4qu"
#define BLYNK_TEMPLATE_NAME "IOT Based Smart Energy Meter"
#define BLYNK_AUTH_TOKEN "a8_y3umEdC34pz_lo6CCh9JXnkqM9HAC"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <LiquidCrystal_I2C.h>
#include "EmonLib.h"
#include <EEPROM.h>

// ✅ FIXED: 16x2 LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

EnergyMonitor emon;

#define vCalibration 90
#define currCalibration 2.6

BlynkTimer timer;

char ssid[] = "realme P1 5G";
char pass[] = "1234567890";

float kWh = 0;
unsigned long lastmillis = 0;

void myTimerEvent()
{
  emon.calcVI(20, 2000);

  // ✅ Energy calculation
  kWh = kWh + emon.apparentPower * (millis() - lastmillis) / 3600000000.0;

  // Serial Monitor
  Serial.print("Vrms: ");
  Serial.print(emon.Vrms, 2);
  Serial.print(" V ");

  Serial.print("Irms: ");
  Serial.print(emon.Irms, 3);
  Serial.print(" A ");

  Serial.print("Power: ");
  Serial.print(emon.apparentPower, 2);
  Serial.print(" W ");

  Serial.print("kWh: ");
  Serial.println(kWh, 5);

  // EEPROM store
  EEPROM.put(0, emon.Vrms);
  EEPROM.put(4, emon.Irms);
  EEPROM.put(8, emon.apparentPower);
  EEPROM.put(12, kWh);

  // ✅ LCD DISPLAY (NO CLEAR = NO FLICKER)

  // Row 1: Voltage & Current
  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(emon.Vrms, 0);
  lcd.print(" "); // clear extra chars

  lcd.setCursor(8, 0);
  lcd.print("I:");
  lcd.print(emon.Irms, 2);
  lcd.print(" ");

  // Row 2: Power & Energy
  lcd.setCursor(0, 1);
  lcd.print("P:");
  lcd.print(emon.apparentPower, 0);
  lcd.print(" ");

  lcd.setCursor(8, 1);
  lcd.print("E:");
  lcd.print(kWh, 3);
  lcd.print(" ");

  // Update time
  lastmillis = millis();

  // Blynk update
  Blynk.virtualWrite(V0, emon.Vrms);
  Blynk.virtualWrite(V2, emon.Irms);
  Blynk.virtualWrite(V3, emon.apparentPower);
  Blynk.virtualWrite(V4, kWh);
}

void setup()
{
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();

  EEPROM.begin(32);

  // Startup screen
  lcd.setCursor(0, 0);
  lcd.print("IoT Energy Meter");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);

  lcd.clear();

  // Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Sensor setup
  emon.voltage(35, vCalibration, 1.7);
  emon.current(34, currCalibration);

  timer.setInterval(2000L, myTimerEvent); // faster update (2 sec)

  lastmillis = millis();
}

void loop()
{
  Blynk.run();
  timer.run();
}