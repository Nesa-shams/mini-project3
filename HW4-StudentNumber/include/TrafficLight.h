#pragma once
#include "TrafficElement.h"

enum class LightState { Red, Yellow, Green };

/**
 * @brief Traffic light rule.
 */
class TrafficLight final : public TrafficElement {
private:
    LightState state;

public:
    explicit TrafficLight(LightState st = LightState::Red);

    LightState getState() const { return state; }
    void setState(LightState st) { state = st; }

    bool allows(const Vehicle& v) const override;
    void printRule() const override;
};

// Required operator overloading: LightState == TrafficLight
bool operator==(LightState s, const TrafficLight& light);
bool operator==(const TrafficLight& light, LightState s);
