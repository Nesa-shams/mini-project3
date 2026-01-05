#pragma once
#include <iostream>

class Vehicle;

/**
 * @brief Abstract base class for all traffic rules/elements.
 *
 * Each rule can:
 * - allow/deny movement
 * - optionally apply an effect to a vehicle (e.g., clamp speed)
 *
 * Adding new rules should not require changes to existing code.
 */
class TrafficElement {
public:
    virtual ~TrafficElement() = default;

    // Required by problem statement
    virtual bool allows(const Vehicle& v) const = 0;
    virtual void printRule() const;

    // Extension point (keeps Intersection generic; no dynamic_cast required)
    virtual void apply(Vehicle& /*v*/) const {}
};
