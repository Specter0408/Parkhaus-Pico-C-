#include "ParkingSystem.h"

ParkingSystem::ParkingSystem(Gate& gate, Clock& clock) : gate(gate), clock(clock) {}

int ParkingSystem::findCar(const std::string& plate) const {
    for (int i = 0; i < MAX_CARS; i++)
        if (cars[i].active && cars[i].plate == plate) return i;
    return -1;
}

bool ParkingSystem::enter(const std::string& plate) {
    if (plate.empty() || findCar(plate) != -1) return false;
    for (int i = 0; i < MAX_CARS; i++) {
        if (!cars[i].active) {
            cars[i] = {plate, clock.now(), false, true};
            gate.open();
            return true;
        }
    }
    return false;
}

float ParkingSystem::price(const std::string& plate) const {
    int i = findCar(plate);
    if (i == -1) return -1;
    return ((clock.now() - cars[i].entryTime) / 3600000.0f) * 2.0f;
}

unsigned long ParkingSystem::minutes(const std::string& plate) const {
    int i = findCar(plate);
    if (i == -1) return 0;
    return (clock.now() - cars[i].entryTime) / 60000UL;
}

bool ParkingSystem::pay(const std::string& plate, float amount) {
    int i = findCar(plate);
    if (i == -1 || cars[i].paid || amount < price(plate)) return false;
    cars[i].paid = true;
    return true;
}

bool ParkingSystem::isPaid(const std::string& plate) const {
    int i = findCar(plate);
    return i != -1 && cars[i].paid;
}

bool ParkingSystem::leave(const std::string& plate) {
    int i = findCar(plate);
    if (i == -1 || !cars[i].paid) return false;
    gate.open();
    cars[i].active = false;
    cars[i].plate.clear();
    return true;
}

int ParkingSystem::count() const {
    int total = 0;
    for (const Car& car : cars) if (car.active) total++;
    return total;
}
