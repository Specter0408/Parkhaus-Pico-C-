#include <Arduino.h>
#include <Servo.h>
#include "ParkingSystem.h"

Servo servo;

const int SERVO_PIN = 8;
const int MAX_CARS = 20;
const float PRICE_PER_HOUR = 2.0;
const int GATE_OPEN_ANGLE = 90;
const int GATE_CLOSED_ANGLE = 0;
const unsigned long GATE_OPEN_TIME_MS = 10000;
const unsigned long MS_PER_HOUR = 3600000UL;
const unsigned long MS_PER_MINUTE = 60000UL;
const int MINUTES_PER_HOUR = 60;

struct Car {
    String plate;
    unsigned long entryTime;
    bool isPaid;
    bool isActive;
};

Car cars[MAX_CARS];

void openGate() {
    Serial.println("Schranke wird geoeffnet...");
    servo.write(GATE_OPEN_ANGLE);
    delay(GATE_OPEN_TIME_MS);
    servo.write(GATE_CLOSED_ANGLE);
    Serial.println("Schranke geschlossen.");
}

int findCar(String plate) {
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].isActive && cars[i].plate == plate) {
            return i;
        }
    }
    return -1;
}

unsigned long getParkingDuration(int index) {
    return millis() - cars[index].entryTime;
}

float calculatePrice(int index) {
    float hours = getParkingDuration(index) / (float)MS_PER_HOUR;
    return hours * PRICE_PER_HOUR;
}

void registerCar(int index, String plate) {
    cars[index].plate = plate;
    cars[index].entryTime = millis();
    cars[index].isPaid = false;
    cars[index].isActive = true;
}

void enterCar(String plate) {
    if (plate.length() == 0) {
        Serial.println("Bitte Autonummer angeben.");
        return;
    }
    if (findCar(plate) != -1) {
        Serial.println("Dieses Auto ist bereits im Parkhaus!");
        return;
    }
    for (int i = 0; i < MAX_CARS; i++) {
        if (!cars[i].isActive) {
            registerCar(i, plate);
            Serial.println("Auto registriert: " + plate);
            Serial.println("Eintrittszeit gespeichert.");
            openGate();
            return;
        }
    }
    Serial.println("Parkhaus ist voll!");
}

void printParkingDuration(int index) {
    unsigned long totalMinutes = getParkingDuration(index) / MS_PER_MINUTE;
    unsigned long hours = totalMinutes / MINUTES_PER_HOUR;
    unsigned long minutes = totalMinutes % MINUTES_PER_HOUR;
    Serial.print("Parkdauer: ");
    Serial.print(hours);
    Serial.print(" Std. ");
    Serial.print(minutes);
    Serial.println(" Min.");
}

float readPaymentAmount() {
    Serial.println("Betrag eingeben:");
    while (!Serial.available()) {
        delay(10);
    }
    String payment = Serial.readStringUntil('\n');
    payment.trim();
    payment.replace(",", ".");
    return payment.toFloat();
}

void payCar(String plate) {
    int index = findCar(plate);
    if (index == -1) {
        Serial.println("Auto nicht gefunden!");
        return;
    }
    if (cars[index].isPaid) {
        Serial.println("Bereits bezahlt!");
        return;
    }
    printParkingDuration(index);
    float price = calculatePrice(index);
    Serial.print("Parkgebuehr: ");
    Serial.print(price, 2);
    Serial.println(" CHF");
    float amount = readPaymentAmount();
    if (amount >= price) {
        cars[index].isPaid = true;
        Serial.println("Zahlung erfolgreich!");
        Serial.print("Rueckgeld: ");
        Serial.print(amount - price, 2);
        Serial.println(" CHF");
    } else {
        Serial.println("Nicht genug bezahlt!");
    }
}

void leaveCar(String plate) {
    int index = findCar(plate);
    if (index == -1) {
        Serial.println("Auto nicht gefunden!");
        return;
    }
    if (!cars[index].isPaid) {
        Serial.println("Bitte zuerst bezahlen!");
        return;
    }
    Serial.println("Ausfahrt erlaubt: " + plate);
    openGate();
    cars[index].isActive = false;
    cars[index].plate = "";
    Serial.println("Auto hat das Parkhaus verlassen.");
}

void showStatus() {
    int count = 0;
    Serial.println("\n===== PARKHAUS STATUS =====");
    for (int i = 0; i < MAX_CARS; i++) {
        if (cars[i].isActive) {
            count++;
            Serial.println(cars[i].plate);
            printParkingDuration(i);
            Serial.print("Status: ");
            if (cars[i].isPaid) {
                Serial.println("Bezahlt");
            } else {
                Serial.println("Nicht bezahlt");
            }
        }
    }
    Serial.print("Belegte Plaetze: ");
    Serial.print(count);
    Serial.print("/");
    Serial.println(MAX_CARS);
}

void setup() {
    Serial.begin(115200);
    Serial.setTimeout(1000);
    servo.attach(SERVO_PIN);
    servo.write(GATE_CLOSED_ANGLE);
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].isActive = false;
    }
    delay(1500);
    Serial.println("\n===== PARKHAUS SYSTEM =====");
    Serial.println("enter AUTONUMMER");
    Serial.println("pay AUTONUMMER");
    Serial.println("leave AUTONUMMER");
    Serial.println("status");
    Serial.println("==========================");
}

void loop() {
    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim();
        if (command.startsWith("enter ")) {
            enterCar(command.substring(6));
        } else if (command.startsWith("pay ")) {
            payCar(command.substring(4));
        } else if (command.startsWith("leave ")) {
            leaveCar(command.substring(6));
        } else if (command == "status") {
            showStatus();
        } else {
            Serial.println("Unbekannter Befehl!");
        }
    }
}
