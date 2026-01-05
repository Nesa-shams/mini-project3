#include "StopSign.h"
#include "Vehicle.h"

bool StopSign::allows(const Vehicle& v) const {
    // Emergency vehicles ignore stop sign requirement
    if (!v.mustStopAtStopSign()) return true;

    // In this logical model: must be fully stopped to be allowed to pass.
    return v.getSpeed() == 0;
}

void StopSign::printRule() const {
    std::cout << "StopSign[rule=must stop then pass]";
}
