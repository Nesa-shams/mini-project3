#pragma once
#include "Vehicle.h"

class TrafficElement;

/**
 * @brief Standard passenger car. Must obey all rules.
 */
class Car final : public Vehicle {
public:
    Car(int id, std::string plate, int speed = 0);

    int maxSpeed() const override { return 180; }
    int priority() const override { return 10; }

    bool canMove(const TrafficElement& element) const override;
    void printStatus() const override;
};
