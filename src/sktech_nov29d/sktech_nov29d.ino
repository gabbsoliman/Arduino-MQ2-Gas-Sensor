#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define LED 2
#define Buzzer 3
#define Sensor A1

void setup() {
  Serial.begin(9600);
 
  lcd.init();
  lcd.backlight();

  pinMode(LED, OUTPUT);
  pinMode(Buzzer, OUTPUT);
  pinMode(Sensor, INPUT);
}

void loop() {
  int ppm = analogRead(Sensor);
  lcd.setCursor(4, 0);
  lcd.print("AQL: ");
  lcd.print(ppm);
  lcd.print("  ");

  if (ppm > 50) {
    digitalWrite(LED, HIGH);
    digitalWrite(Buzzer, HIGH);
    delay(500);
    digitalWrite(LED, LOW);
    digitalWrite(Buzzer, LOW);
    delay(500);


    lcd.setCursor(4, 1);
    lcd.print("WARNING!");
  }

  else {
    digitalWrite(LED, LOW);
    digitalWrite(Buzzer, LOW);

    lcd.setCursor(4, 1);
    lcd.print("        ");
  }
}
