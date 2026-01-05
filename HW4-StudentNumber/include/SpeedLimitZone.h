#pragma once
#include "TrafficElement.h"

/**
 * @brief Speed limit zone.
 * - allows() can deny if speed too high (unless emergency)
 * - apply() clamps speed for non-emergency vehicles
 */
class SpeedLimitZone final : public TrafficElement {
private:
    int limit;

public:
    explicit SpeedLimitZone(int limit);

    int getLimit() const { return limit; }

    bool allows(const Vehicle& v) const override;
    void apply(Vehicle& v) const override;
    void printRule() const override;
};
