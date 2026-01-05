#pragma once
#include "Vehicle.h"

class TrafficElement;

/**
 * @brief Emergency vehicles may pass red light and ignore stop sign.
 */
class EmergencyVehicle final : public Vehicle {
public:
    EmergencyVehicle(int id, std::string plate, int speed = 0);

    bool hasEmergencyPrivilege() const override { return true; }
    bool mustStopAtStopSign() const override { return false; }

    int maxSpeed() const override { return 220; }
    int priority() const override { return 100; }

    bool canMove(const TrafficElement& element) const override;
    void printStatus() const override;
};
