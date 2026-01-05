#pragma once
#include "Vehicle.h"

class TrafficElement;

/**
 * @brief Bus has higher priority than car, and lower max speed.
 */
class Bus final : public Vehicle {
public:
    Bus(int id, std::string plate, int speed = 0);

    int maxSpeed() const override { return 120; }
    int priority() const override { return 20; }

    bool canMove(const TrafficElement& element) const override;
    void printStatus() const override;
};
