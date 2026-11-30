# Symulator pralki na Arduino (Tinkercad)

Prosty projekt symulatora pralki zbudowany w środowisku **Tinkercad Circuits**. Układ pozwala wybrać jeden z trzech programów prania potencjometrem, wyświetla status i pozostały czas na ekranie LCD I2C oraz steruje silnikiem prądu stałego (symbolizującym bęben pralki) za pośrednictwem przekaźnika SPDT zasilanego z osobnej baterii 9V.

---

## Komponenty

* **Arduino UNO**
* **Wyświetlacz LCD 16x2 z interfejsem I2C**
* **Potencjometr** (wybór programu)
* **Przycisk chwilowy** (Start / Stop)
* **Przekaźnik SPDT (LU-5-R)**
* **Silnik prądu stałego (DC)**
* **Bateria 9V** (zasilanie obwodu silnika)
* Przewody połączeniowe

---

## Schemat połączeń

### 1. Wyświetlacz LCD I2C
* `GND` $\rightarrow$ `GND` (Arduino)
* `VCC` $\rightarrow$ `5V` (Arduino)
* `SDA` $\rightarrow$ `A4` (Arduino)
* `SCL` $\rightarrow$ `A5` (Arduino)

### 2. Przycisk (Start / Stop)
* Jedna nóżka $\rightarrow$ `Pin 7` (Arduino)
* Przeciwna nóżka $\rightarrow$ `GND` (Arduino) *(obsługa przez wbudowany `INPUT_PULLUP`)*

### 3. Potencjometr (wybór programu)
* Lewa nóżka $\rightarrow$ `5V` (Arduino)
* Środkowa nóżka $\rightarrow$ `A0` (Arduino)
* Prawa nóżka $\rightarrow$ `GND` (Arduino)

### 4. Przekaźnik SPDT (LU-5-R), silnik DC i bateria 9V
* **Cewka przekaźnika:**
  * Jeden pin cewki $\rightarrow$ `Pin 8` (Arduino)
  * Drugi pin cewki $\rightarrow$ `GND` (Arduino)
* **Obwód zasilania silnika:**
  * `+` baterii 9V $\rightarrow$ styk `COM` przekaźnika
  * Wybrany styk roboczy przekaźnika (`NO` lub `NC`, w zależności od podpięcia/logiki) $\rightarrow$ czerwony (`+`) pin silnika DC
  * Czarny (`-`) pin silnika DC $\rightarrow$ `-` baterii 9V[cite: 1, 2, 3, 4, 5]

---

## Tryby pracy

1. **1. Pranie (15s)** — odliczanie 15 sekund z aktywnym silnikiem.
2. **2. Wirowanie (10s)** — odliczanie 10 sekund z aktywnym silnikiem.
3. **3. Płukanie (15s)** — odliczanie 15 sekund z aktywnym silnikiem.

---

## Diagram stanów

```text
                +-------------------------------------+
                |        WYBÓR PROGRAMU (Czuwanie)    |
                |  - Silnik wyłączony                 |
                |  - Potencjometr wybiera tryb:       |
                |    1. Pranie (15s)                  |
                |    2. Wirowanie (10s)               |
                |    3. Płukanie (15s)                |
                +-------------------------------------+
                   |                           ^
     [Przycisk Start]            [Czas = 0] lub [Przycisk Stop]
                   v                           |
                +-------------------------------------+
                |         PRACA PROGRAMU              |
                |  - Silnik włączony przez przekaźnik |
                |  - Odliczanie czasu co 1s na LCD    |
                +-------------------------------------+
                   |
             [Czas = 0]
                   v
                +-------------------------------------+
                |           KONIEC CYKLU              |
                |  - Silnik wyłączony                 |
                |  - Komunikat "Koniec cyklu!" (2.5s) |
                +-------------------------------------+
                   |
                   +---- (powrót do WYBÓR PROGRAMU)
