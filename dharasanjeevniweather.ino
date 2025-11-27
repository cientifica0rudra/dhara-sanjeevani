#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
#include <Adafruit_BMP085.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// BMP180
Adafruit_BMP085 bmp;

char auth[] = "DUYNCa-G6elL3FGBWDSmSxgxFeYYMnAl";
char ssid[] = "EDIMY";
char pass[] = "#mylove#";

DHT dht(D3, DHT11);

BlynkTimer timer;

#define rain A0
#define light D0

void setup() {
  Serial.begin(9600);

  // LCD FIX → Using begin instead of init
  lcd.begin();
  lcd.backlight();

  // BMP180 start
  if (!bmp.begin()) {
    lcd.setCursor(0,0);
    lcd.print("BMP ERROR!");
    while (1);
  }

  // Blynk
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 8080);

  dht.begin();

  lcd.setCursor(0,0);
  lcd.print("BY Rudra...");
  lcd.setCursor(4,1);
  lcd.print("404 ERROR");
  delay(3000);
  lcd.clear();

  timer.setInterval(800L, DHT11sensor);
  timer.setInterval(800L, rainSensor);
  timer.setInterval(800L, pressureSensor);
  timer.setInterval(800L, LDRsensor);
}

// DHT11 SENSOR FUNCTION
void DHT11sensor() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) return;

  Blynk.virtualWrite(V0, t);
  Blynk.virtualWrite(V1, h);

  lcd.setCursor(0,0);
  lcd.print("T:");
  lcd.print(t);
  lcd.print(" H:");
  lcd.print(h);
}

// RAIN SENSOR FUNCTION
void rainSensor() {
  int value = analogRead(rain);
  value = map(value, 0, 1024, 0, 100);

  Blynk.virtualWrite(V2, value);

  lcd.setCursor(0,1);
  lcd.print("R:");
  lcd.print(value);
  lcd.print("   ");
}

// PRESSURE SENSOR FUNCTION
void pressureSensor() {
  float p = bmp.readPressure(); // Pa

  Blynk.virtualWrite(V3, p);

  lcd.setCursor(8,1);
  lcd.print("P:");
  lcd.print(p/100);  // hPa
}

// LDR SENSOR FUNCTION
void LDRsensor() {
  bool value = digitalRead(light);

  WidgetLED LED(V4);
  if (value == 0) LED.on();
  else LED.off();
}

void loop() {
  Blynk.run();
  timer.run();
}
