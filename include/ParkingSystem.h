#pragma once
#include <string>

// Schnittstellen: Im Test durch einfache Doubles ersetzt.
class Gate {
public:
    virtual ~Gate() = default;
    virtual void open() = 0;
};
class Clock {
public:
    virtual ~Clock() = default;
    virtual unsigned long now() = 0;
};

class ParkingSystem {
    struct Car {
        std::string plate;
        unsigned long entryTime = 0;
        bool paid = false;
        bool active = false;
    };
    static const int MAX_CARS = 20;
    Car cars[MAX_CARS];
    Gate& gate;
    Clock& clock;
    int findCar(const std::string& plate) const;
public:
    ParkingSystem(Gate& gate, Clock& clock);
    bool enter(const std::string& plate);
    bool pay(const std::string& plate, float amount);
    bool leave(const std::string& plate);
    float price(const std::string& plate) const;
    bool isPaid(const std::string& plate) const;
    int count() const;
    unsigned long minutes(const std::string& plate) const;
};
