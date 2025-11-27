#include <LiquidCrystal_I2C.h>
#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

//Initialize the LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

char auth[] = "7_AAQyaQ3sn1qeQHMjByJjlQAv3WX_Bl";
char ssid[] = "EDIMY";
char pass[] = "#mylove#";

BlynkTimer timer;
bool Relay = 0;

//Define component pins
#define sensor A0
#define waterPump D3

void setup() {
  Serial.begin(9600);

  pinMode(waterPump, OUTPUT);
  digitalWrite(waterPump, HIGH); //Pump OFF

  lcd.begin();
  lcd.backlight();

  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);

  lcd.setCursor(1, 0);
  lcd.print("by 404 ERROR ");
  
  for (int a = 0; a <= 15; a++) {
    lcd.setCursor(a, 1);
    lcd.print(".");
    delay(200);
  }

  lcd.clear();
  lcd.setCursor(1, 0);
  lcd.print("System Loading");

  for (int a = 0; a <= 15; a++) {
    lcd.setCursor(a, 1);
    lcd.print(".");
    delay(200);
  }

  lcd.clear();

  //Call the function
  timer.setInterval(500L, soilMoistureSensor);
}

//Get button value from Blynk
BLYNK_WRITE(V1) {
  Relay = param.asInt();

  if (Relay == 1) {
    digitalWrite(waterPump, LOW);
    lcd.setCursor(0, 1);
    lcd.print("Motor is ON  ");
  } else {
    digitalWrite(waterPump, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("Motor is OFF ");
  }
}

//Soil moisture function
void soilMoistureSensor() {
  int value = analogRead(sensor);
  value = map(value, 0, 1023, 0, 100);
  value = 100 - value;

  Blynk.virtualWrite(V0, value);

  lcd.setCursor(0, 0);
  lcd.print("Moisture:");
  lcd.print(value);
  lcd.print("% ");
}

void loop() {
  Blynk.run();
  timer.run();
}
