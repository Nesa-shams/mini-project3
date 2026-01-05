#pragma once
#include "TrafficElement.h"

/**
 * @brief Stop sign rule.
 * In this logical model: normal vehicles must reach speed==0 before passing.
 */
class StopSign final : public TrafficElement {
public:
    bool allows(const Vehicle& v) const override;
    void printRule() const override;
};
