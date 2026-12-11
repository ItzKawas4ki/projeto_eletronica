#include <LiquidCrystal_I2C.h>
#include <Ultrasonic.h>

#define RED 4
#define YELLOW 3
#define GREEN 2
#define TRIG 8
#define ECHO 9
#define BUZZER 12
#define MUITO_PERTO 7
#define PERTO 15

Ultrasonic Sensor(TRIG, ECHO);
LiquidCrystal_I2C lcd(0x27, 16, 2);
int distancia;

int lerDistanciaEstavel() {
  int soma = 0;
  int validas = 0;

  for (int i = 0; i < 3; i++) {
    int d = Sensor.read();
    if (d > 0 && d < 300) {
      soma += d;
      validas++;
    }
    delay(30);
  }

  if (validas == 0) return 357;
  return soma / validas;
}

void PiPiPi(int distancia) {
  if (distancia < MUITO_PERTO) {
    tone(BUZZER, 269);
    delay(100);
    noTone(BUZZER);
    delay(100);
  }
  else if (distancia < PERTO) {
    tone(BUZZER, 269);
    delay(150);
    noTone(BUZZER);
    delay(300);
  }
  else {
    noTone(BUZZER);
  }
}

void setup() {
  for (int i = 2; i < 5; i++) {
    pinMode(i, OUTPUT);
  }
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  distancia = lerDistanciaEstavel();

  lcd.setCursor(0, 0);
  lcd.print("Distancia: ");
  lcd.setCursor(0, 1);
  lcd.print(distancia);
  lcd.print(" cm   ");

  for (int i = 2; i < 5; i++) {
    digitalWrite(i, LOW);
  }

  if (distancia < MUITO_PERTO) {
    digitalWrite(RED, HIGH);
  }
  else if (distancia < PERTO) {
    digitalWrite(YELLOW, HIGH);
  }
  else {
    digitalWrite(GREEN, HIGH);
  }

  PiPiPi(distancia);
}