#include "EmergencyVehicle.h"
#include "TrafficElement.h"

EmergencyVehicle::EmergencyVehicle(int id, std::string plate, int speed)
    : Vehicle(id, std::move(plate), speed) {}

bool EmergencyVehicle::canMove(const TrafficElement& element) const {
    return element.allows(*this);
}

void EmergencyVehicle::printStatus() const {
    std::cout << "EmergencyVehicle[id=" << id
              << ", plate=" << plate
              << ", speed=" << speed << "]";
}
