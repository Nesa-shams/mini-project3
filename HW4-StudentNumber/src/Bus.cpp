#include "Bus.h"
#include "TrafficElement.h"

Bus::Bus(int id, std::string plate, int speed)
    : Vehicle(id, std::move(plate), speed) {}

bool Bus::canMove(const TrafficElement& element) const {
    return element.allows(*this);
}

void Bus::printStatus() const {
    std::cout << "Bus[id=" << id
              << ", plate=" << plate
              << ", speed=" << speed << "]";
}
