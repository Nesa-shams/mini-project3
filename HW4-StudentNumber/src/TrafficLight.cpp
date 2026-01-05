#include "TrafficLight.h"
#include "Vehicle.h"

static const char* toString(LightState s) {
    switch (s) {
        case LightState::Red: return "Red";
        case LightState::Yellow: return "Yellow";
        case LightState::Green: return "Green";
    }
    return "Unknown";
}

TrafficLight::TrafficLight(LightState st) : state(st) {}

bool TrafficLight::allows(const Vehicle& v) const {
    // Green: everyone passes
    if (state == LightState::Green) return true;

    // Yellow: allow if slow enough OR emergency
    if (state == LightState::Yellow) return v.hasEmergencyPrivilege() || v.getSpeed() <= 60;

    // Red: only emergency vehicles pass
    return v.hasEmergencyPrivilege();
}

void TrafficLight::printRule() const {
    std::cout << "TrafficLight[state=" << toString(state) << "]";
}

// Operator: LightState == TrafficLight
bool operator==(LightState s, const TrafficLight& light) {
    return light.getState() == s;
}
bool operator==(const TrafficLight& light, LightState s) {
    return light.getState() == s;
}
