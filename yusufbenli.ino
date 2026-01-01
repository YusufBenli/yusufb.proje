#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// LCD
LiquidCrystal_I2C lcd(0x27,16,2); // I2C adresini kendi modülüne göre değiştir

// LED pinleri
#define LED_MAVI 3
#define LED_KIRMIZI 4
#define LED_YESIL 5

void setup() {
  dht.begin();
  lcd.init();
  lcd.backlight();

  // Başlıkları yaz
  lcd.setCursor(0,0);
  lcd.print("Sicaklik:     C");
  lcd.setCursor(0,1);
  lcd.print("Nem:         %");

  // LED pinlerini çıkış yap
  pinMode(LED_MAVI, OUTPUT);
  pinMode(LED_KIRMIZI, OUTPUT);
  pinMode(LED_YESIL, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  float sicaklik = dht.readTemperature();
  float nem = dht.readHumidity();

  if (isnan(sicaklik) || isnan(nem)) {
    lcd.setCursor(0,0);
    lcd.print("Sensor error!   ");
    lcd.setCursor(0,1);
    lcd.print("                ");
    delay(2000);
    return;
  }

  // LCD değerlerini güncelle
  lcd.setCursor(10,0); // "Sicaklik:" sonrası
  lcd.print("    ");   // önce eski değeri sil
  lcd.setCursor(10,0);
  lcd.print(sicaklik);

  lcd.setCursor(5,1); // "Nem:" sonrası
  lcd.print("    ");   // eski değeri sil
  lcd.setCursor(5,1);
  lcd.print(nem);

  // LED kontrolü
  if (sicaklik < 25) {
    digitalWrite(LED_MAVI, HIGH);
    digitalWrite(LED_KIRMIZI, LOW);
    digitalWrite(LED_YESIL, LOW);
  } 
  else if (sicaklik > 25) {
    digitalWrite(LED_MAVI, LOW);
    digitalWrite(LED_KIRMIZI, HIGH);
    digitalWrite(LED_YESIL, LOW);
  } 
  else { // sicaklik == 25
    digitalWrite(LED_MAVI, LOW);
    digitalWrite(LED_KIRMIZI, LOW);
    digitalWrite(LED_YESIL, HIGH);
  }

  delay(2000); // DHT11 için güvenli okuma aralığı
}