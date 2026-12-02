#include <Arduino.h>
#include <Servo.h>
#include "ParkingSystem.h"

Servo servo;

class ServoGate : public Gate {
public:
    void open() override {
        Serial.println("Schranke wird geoeffnet...");
        servo.write(90);
        delay(10000);
        servo.write(0);
        Serial.println("Schranke geschlossen.");
    }
};
class PicoClock : public Clock {
public:
    unsigned long now() override { return millis(); }
};

ServoGate gate;
PicoClock clockSource;
ParkingSystem parking(gate, clockSource);

void setup() {
    Serial.begin(115200);
    Serial.setTimeout(1000);
    servo.attach(8);
    servo.write(0);
    delay(1500);
    Serial.println("\n===== PARKHAUS SYSTEM =====");
    Serial.println("enter AUTONUMMER");
    Serial.println("pay AUTONUMMER");
    Serial.println("leave AUTONUMMER");
    Serial.println("status");
}

void loop() {
    if (!Serial.available()) return;
    String command = Serial.readStringUntil('\n');
    command.trim();
    if (command.startsWith("enter ")) {
        String plate = command.substring(6);
        Serial.println(parking.enter(plate.c_str()) ? "Auto registriert." : "Einfahrt nicht moeglich.");
    } else if (command.startsWith("pay ")) {
        String plate = command.substring(4);
        std::string key = plate.c_str();
        float price = parking.price(key);
        if (price < 0 || parking.isPaid(key)) {
            Serial.println("Auto nicht gefunden oder bereits bezahlt!");
            return;
        }
        Serial.print("Parkdauer: ");
        Serial.print(parking.minutes(key));
        Serial.println(" Minuten");
        Serial.print("Parkgebuehr: ");
        Serial.print(price, 2);
        Serial.println(" CHF");
        Serial.println("Betrag eingeben:");
        while (!Serial.available()) delay(10);
        String payment = Serial.readStringUntil('\n');
        payment.trim();
        payment.replace(",", ".");
        float amount = payment.toFloat();
        if (parking.pay(key, amount)) {
            Serial.println("Zahlung erfolgreich!");
            Serial.print("Rueckgeld: ");
            Serial.println(amount - price, 2);
        } else Serial.println("Nicht genug bezahlt!");
    } else if (command.startsWith("leave ")) {
        String plate = command.substring(6);
        Serial.println(parking.leave(plate.c_str()) ? "Auto hat das Parkhaus verlassen." : "Ausfahrt nicht moeglich: Auto fehlt oder nicht bezahlt.");
    } else if (command == "status") {
        Serial.print("Belegte Plaetze: ");
        Serial.print(parking.count());
        Serial.println("/20");
    } else Serial.println("Unbekannter Befehl!");
}
