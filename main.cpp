#include <Adafruit_LiquidCrystal.h>

Adafruit_LiquidCrystal lcd(0);

const int pinPrzycisk = 7;
const int pinPrzekaznik = 8;
const int pinPotencjometr = A0;

// Ustawienia przekaźnika — jeśli działa na odwrót, zamień te dwie wartości miejscami
const int WLACZ_SILNIK = LOW;
const int WYLACZ_SILNIK = HIGH;

bool pralkaDziala = false;
int wybranyProgram = 1;
int pozostalyCzas = 0;
unsigned long ostatniCzas = 0;

void setup() {
  pinMode(pinPrzycisk, INPUT_PULLUP);
  pinMode(pinPrzekaznik, OUTPUT);
  digitalWrite(pinPrzekaznik, WYLACZ_SILNIK);

  lcd.begin(16, 2);
  lcd.setBacklight(1);

  lcd.setCursor(0, 0);
  lcd.print("Pralka Arduino");
  delay(1500);
  lcd.clear();
}

void loop() {
  if (digitalRead(pinPrzycisk) == LOW) {
    delay(200);
    pralkaDziala = !pralkaDziala;
    ostatniCzas = millis();
    if (!pralkaDziala) {
      digitalWrite(pinPrzekaznik, WYLACZ_SILNIK);
    }
    lcd.clear();
  }

  if (!pralkaDziala) {
    digitalWrite(pinPrzekaznik, WYLACZ_SILNIK);

    int odczytPot = analogRead(pinPotencjometr);

    lcd.setCursor(0, 0);
    lcd.print("Wybierz tryb:");
    lcd.setCursor(0, 1);

    if (odczytPot < 341) {
      wybranyProgram = 1;
      pozostalyCzas = 15;
      lcd.print("1. Pranie (15s) ");
    } else if (odczytPot < 682) {
      wybranyProgram = 2;
      pozostalyCzas = 10;
      lcd.print("2. Wirowanie(10s)");
    } else {
      wybranyProgram = 3;
      pozostalyCzas = 15;
      lcd.print("3. Plukanie(15s)");
    }
  } else {
    digitalWrite(pinPrzekaznik, WLACZ_SILNIK);

    lcd.setCursor(0, 0);
    if (wybranyProgram == 1) {
      lcd.print("Trwa: Pranie    ");
    } else if (wybranyProgram == 2) {
      lcd.print("Trwa: Wirowanie ");
    } else {
      lcd.print("Trwa: Plukanie  ");
    }

    lcd.setCursor(0, 1);
    lcd.print("Czas: ");
    lcd.print(pozostalyCzas);
    lcd.print(" s       ");

    if (millis() - ostatniCzas >= 1000) {
      ostatniCzas = millis();
      pozostalyCzas--;

      if (pozostalyCzas <= 0) {
        pralkaDziala = false;
        digitalWrite(pinPrzekaznik, WYLACZ_SILNIK);
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Koniec cyklu!");
        delay(2500);
        lcd.clear();
      }
    }
  }
}