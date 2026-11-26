# Avoiding Traffic Accidents System with IoT

An Arduino-based system that warns the driver about a vehicle that is about to cross their path,
and in its final version sends the accident location by SMS (GSM + GPS).

🇬🇷 [Ελληνική έκδοση παρακάτω](#ελληνικά)

## Table of Contents

- [Overview](#overview)
- [Phase 1: distance warning with LCD](#phase-1-distance-warning-with-lcd)
- [Phase 2: GSM and GPS](#phase-2-gsm-and-gps)
- [Hardware](#hardware)
- [Wiring](#wiring)
- [Getting started](#getting-started)
- [Repository layout](#repository-layout)
- [Ελληνικά](#ελληνικά)

## Overview

Two ultrasonic sensors measure the distance to an approaching vehicle. Depending on that distance,
the driver gets a light warning (LED) or a light and sound warning (LED + buzzer), so the accident
can be avoided. The final version adds GSM and GPS modules so that, in case of an accident, emergency
services and the victim's relatives can find where it happened.

## Phase 1: distance warning with LCD

In the first phase the system detects the distance between the driver and the vehicle that is about
to cross their path. Depending on the distance, the driver is warned with a sound and light alert or
with a light alert only, to help avoid a traffic accident. A 16x2 LCD shows the distances measured by
the sensors.

Code: [`sketch_12may_assigment/sketch_12may_assigment.ino`](sketch_12may_assigment/sketch_12may_assigment.ino)

<img src="1.jpg" width="500" alt="Phase 1 prototype with LCD">

## Phase 2: GSM and GPS

In the second and final phase the LCD was removed due to equipment limits, and GSM and GPS were
added, so that in case of an accident emergency services and the victim's relatives can locate
where the traffic accident happened.

Code: [`final_code_Avoiding_trafic_system with IoT/final_code_Avoiding_trafic_system with IoT.ino`](final_code_Avoiding_trafic_system%20with%20IoT/final_code_Avoiding_trafic_system%20with%20IoT.ino)

<img src="2.jpg" width="500" alt="Phase 2 prototype with GSM and GPS">

## Hardware

| Component | Model | Phase |
|---|---|---|
| Microcontroller | Arduino Uno *(to be confirmed)* | 1, 2 |
| Ultrasonic distance sensor ×2 | HC-SR04 type (trig/echo, up to 400 cm) *(to be confirmed)* | 1, 2 |
| LCD display | 16x2, HD44780-compatible (4-bit mode) | 1 |
| GSM module | SIM800L + SIM card | 2 |
| GPS module | NMEA serial module at 9600 baud, e.g. NEO-6M *(to be confirmed)* | 2 |
| LED + resistor | any 5 mm LED, ~220 Ω | 1, 2 |
| Buzzer | active buzzer | 1, 2 |
| Power | USB / 5 V for the Arduino; the SIM800L needs its own 3.7–4.2 V supply able to give ~2 A peaks | 2 |

## Wiring

Pin numbers are taken directly from the code.

**Phase 1** (`sketch_12may_assigment.ino`)

| Signal | Arduino pin |
|---|---|
| Sensor 1 TRIG / ECHO | 13 / 10 |
| Sensor 2 TRIG / ECHO | 11 / 8 |
| LED | 1 |
| Buzzer | 9 |
| LCD RS / E | 6 / 7 |
| LCD D4 / D5 / D6 / D7 | 2 / 3 / 4 / 5 |

**Phase 2** (`final_code_Avoiding_trafic_system with IoT.ino`)

| Signal | Arduino pin |
|---|---|
| Sensor 1 TRIG / ECHO | 8 / 13 |
| Sensor 2 TRIG / ECHO | 5 / 4 |
| LED | 7 |
| Buzzer | 6 |
| SIM800L TX → Arduino RX / SIM800L RX ← Arduino TX | 11 / 10 |
| GPS TX → Arduino RX / GPS RX ← Arduino TX | 12 / 9 |

All modules share a common GND with the Arduino.

> Wiring diagram: *(to be added, e.g. a Fritzing export)*

## Getting started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Libraries: `LiquidCrystal` and `SoftwareSerial` ship with the Arduino IDE, nothing extra to install.
3. Open the sketch of the phase you want (see [Repository layout](#repository-layout)).
4. Phase 2 only: replace the phone number in the line
   `serial_gsm.println("AT+CMGS=\"+11111111111112\"");` with the number that should receive the SMS,
   e.g. `"+30XXXXXXXXXX"`. Use a SIM card without a PIN.
5. Select **Tools → Board → Arduino Uno** and the correct port, then **Upload**.
6. Open the **Serial Monitor** at **9600 baud** to see the GSM responses.

## Repository layout

```
.
├── sketch_12may_assigment/                        Phase 1 (ultrasonic sensors + LCD)
├── final_code_Avoiding_trafic_system with IoT/    Phase 2 (ultrasonic sensors + GSM + GPS)
├── 1.jpg                                          Phase 1 prototype
├── 2.jpg                                          Phase 2 prototype
└── README.md
```

---

## Ελληνικά

### 1ο μέρος
Στην πρώτη φάση το σύστημά μας ανιχνεύει την απόσταση που απέχει ο οδηγός από το όχημα που πρόκειται
να διασταυρωθεί και, ανάλογα με την απόσταση, ο οδηγός ειδοποιείται με ηχητική και φωτεινή ειδοποίηση
ή μόνο με φωτεινή ειδοποίηση, ώστε να μπορέσει να αποφευχθεί το τροχαίο ατύχημα. Επίσης διαθέτει μια
οθόνη LCD, η οποία δείχνει την απόσταση που ανιχνεύουν οι αισθητήρες του συστήματός μας.

<img src="1.jpg" width="500" alt="Πρωτότυπο 1ης φάσης με οθόνη LCD">

### 2ο μέρος
Στη δεύτερη και τελική φάση του συστήματός μας έχει αφαιρεθεί η οθόνη LCD λόγω εξοπλισμού και έχουν
προστεθεί οι τεχνολογίες GSM και GPS, ώστε σε περίπτωση ατυχήματος να μπορέσουν οι υπηρεσίες και οι
συγγενείς του θύματος να εντοπίσουν σε ποια τοποθεσία έγινε το τροχαίο ατύχημα.

<img src="2.jpg" width="500" alt="Πρωτότυπο 2ης φάσης με GSM και GPS">

### Υλικό
Arduino Uno, 2 υπερηχητικοί αισθητήρες τύπου HC-SR04, οθόνη LCD 16x2 (1η φάση), SIM800L με κάρτα SIM
και GPS module (2η φάση), LED, buzzer. Αναλυτικός πίνακας και συνδεσμολογία: [Hardware](#hardware),
[Wiring](#wiring).

### Εκτέλεση
1. Εγκαταστήστε το Arduino IDE (οι βιβλιοθήκες `LiquidCrystal` και `SoftwareSerial` περιλαμβάνονται).
2. Ανοίξτε το `.ino` της φάσης που θέλετε.
3. Στη 2η φάση βάλτε στη γραμμή `AT+CMGS` τον αριθμό που θα λάβει το SMS, π.χ. `"+30XXXXXXXXXX"`
   (κάρτα SIM χωρίς PIN).
4. **Tools → Board → Arduino Uno**, επιλέξτε θύρα και **Upload**.
5. Serial Monitor στα **9600 baud**.
