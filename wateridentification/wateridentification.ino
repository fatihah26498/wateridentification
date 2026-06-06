#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TDS_PIN 36      // GPIO36 (VP)
#define RELAY_PIN 27

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Batas TDS air layak
const float TDS_AMAN = 300.0;

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);

  // Relay OFF saat awal (active LOW)
  digitalWrite(RELAY_PIN, HIGH);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Water");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring");
  delay(2000);

  lcd.clear();
}

void loop() {

  // Baca sensor TDS
  int analogValue = analogRead(TDS_PIN);

  // Konversi ke tegangan
  float voltage = analogValue * (3.3 / 4095.0);

  // Konversi ke TDS (sementara)
  float tdsValue = voltage * 500;

  Serial.print("TDS: ");
  Serial.print(tdsValue);
  Serial.println(" ppm");

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("TDS:");
  lcd.print((int)tdsValue);
  lcd.print("ppm");

  if (tdsValue <= TDS_AMAN) {

    // AIR LAYAK → Pompa ON
    digitalWrite(RELAY_PIN, LOW);

    lcd.setCursor(0, 1);
    lcd.print("AIR LAYAK");

    Serial.println("POMPA ON");
  }
  else {

    // AIR TIDAK LAYAK → Pompa OFF
    digitalWrite(RELAY_PIN, HIGH);

    lcd.setCursor(0, 1);
    lcd.print("AIR TDK LAYAK");

    Serial.println("POMPA OFF");
  }

  delay(5000);
}