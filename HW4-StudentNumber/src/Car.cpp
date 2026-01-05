#include "Car.h"
#include "TrafficElement.h"

Car::Car(int id, std::string plate, int speed)
    : Vehicle(id, std::move(plate), speed) {}

bool Car::canMove(const TrafficElement& element) const {
    return element.allows(*this);
}

void Car::printStatus() const {
    std::cout << "Car[id=" << id
              << ", plate=" << plate
              << ", speed=" << speed << "]";
}
