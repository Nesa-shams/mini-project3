#include "SpeedLimitZone.h"
#include "Vehicle.h"

SpeedLimitZone::SpeedLimitZone(int limit_) : limit(limit_) {
    if (limit < 10) limit = 10;
}

bool SpeedLimitZone::allows(const Vehicle& v) const {
    // Emergency vehicles can exceed limits (logical privilege)
    if (v.hasEmergencyPrivilege()) return true;
    return v.getSpeed() <= limit;
}

void SpeedLimitZone::apply(Vehicle& v) const {
    if (!v.hasEmergencyPrivilege() && v.getSpeed() > limit) {
        // Clamp to limit (logical enforcement)
        v.setSpeed(limit);
    }
}

void SpeedLimitZone::printRule() const {
    std::cout << "SpeedLimitZone[limit=" << limit << "]";
}
