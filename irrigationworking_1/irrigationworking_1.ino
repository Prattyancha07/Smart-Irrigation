#include <Wire.h>
#include <BH1750.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>


#define DHTPIN D5
#define DHTTYPE DHT22
#define RELAY 16        // D0
#define TRIG D6
#define ECHO D7
#define SOIL A0


BH1750 lightMeter;
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);


int soil = 0;
int soilPercent = 0;
float temp = 0;
float hum = 0;
float lux = 0;
long distance = 0;


long readUltrasonic() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH);
  long dist = duration * 0.034 / 2;
  return dist;
}


void slideText(String line1, String line2) {
  for (int i = 0; i < 16; i++) {
    lcd.clear();
    lcd.setCursor(16 - i, 0);
    lcd.print(line1);
    lcd.setCursor(16 - i, 1);
    lcd.print(line2);
    delay(150);
  }
}


void setup() {
  Serial.begin(9600);

  pinMode(RELAY, OUTPUT);
  digitalWrite(RELAY, HIGH); // pump OFF

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Wire.begin(D2, D1);

  lightMeter.begin();
  lcd.init();
  lcd.backlight();
  dht.begin();
}


void loop() {

  
  soil = analogRead(SOIL);
  soilPercent = map(soil, 850, 350, 0, 100);
  soilPercent = constrain(soilPercent, 0, 100);

  
  temp = dht.readTemperature();
  hum = dht.readHumidity();

  
  lux = lightMeter.readLightLevel();

  
  distance = readUltrasonic();

  
  if (soilPercent < 25) {
    digitalWrite(RELAY, LOW);  // ON
  } else {
    digitalWrite(RELAY, HIGH); // OFF
  }

  
  String waterStatus;
  if (distance < 5) {
    waterStatus = "FULL";
  } else if (distance < 12) {
    waterStatus = "HALF";
  } else {
    waterStatus = "EMPTY";
  }

  
  String timeStatus;
  if (lux < 10) {
    timeStatus = "Time: Night";
  } else {
    timeStatus = "Time: Day";
  }

  // -------- SCREEN 1 --------
  slideText("Temperature:" + String(temp,0) + "C",
            "Humidity:" + String(hum,0) + "%");

  delay(1000);

  // -------- SCREEN 2 --------
  slideText("Soil:" + String(soilPercent) + "%",
            "Pump:" + String((soilPercent < 30) ? "ON" : "OFF"));

  delay(1000);

  // -------- SCREEN 3 --------
  slideText("Water:" + waterStatus,
            timeStatus);

  delay(1000);
}