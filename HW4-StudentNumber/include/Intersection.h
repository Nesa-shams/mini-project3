#pragma once
#include <vector>
#include <iostream>
#include "Vehicle.h"
#include "TrafficElement.h"

/**
 * @brief Intersection orchestrates vehicles and rules.
 *
 * Owns the raw pointers (as requested by the statement) and deletes them in destructor.
 */
class Intersection {
private:
    std::vector<Vehicle*> vehicles;
    std::vector<TrafficElement*> rules;

public:
    Intersection() = default;
    ~Intersection();

    void addVehicle(Vehicle* v);
    void addRule(TrafficElement* rule);

    bool canVehicleMove(const Vehicle& v) const;
    void applyRulesTo(Vehicle& v) const;

    void step();               // one logical tick: apply + decide + move/stop
    bool isGridlock() const;   // no vehicle can move
    void printStatus() const;
};
