#include "Vehicle.h"

int Vehicle::totalVehicles = 0;
int Vehicle::nextAutoId = 1;

Vehicle::Vehicle(int id_, std::string plate_, int speed_)
    : id(id_), plate(std::move(plate_)), speed(0) {
    ++totalVehicles;
    setSpeed(speed_);
}

Vehicle::~Vehicle() {
    --totalVehicles;
}

void Vehicle::setSpeed(int s) {
    if (s < 0) s = 0;
    if (s > maxSpeed()) s = maxSpeed();
    speed = s;
}

void Vehicle::increaseSpeed(int delta) {
    setSpeed(speed + delta);
}

void Vehicle::move() {
    // In this project, "move" is logical. If allowed to move while speed is 0,
    // we give a small default forward speed.
    if (speed == 0) setSpeed(10);
}

void Vehicle::printStatus() const {
    std::cout << "Vehicle[id=" << id
              << ", plate=" << plate
              << ", speed=" << speed << "]";
}

// Operator: int + Vehicle (increase speed with clamping)
Vehicle& operator+(int delta, Vehicle& v) {
    v.increaseSpeed(delta);
    return v;
}

// Operator: Vehicle < Vehicle (compare right-of-way priority)
bool operator<(const Vehicle& a, const Vehicle& b) {
    if (a.priority() != b.priority()) return a.priority() < b.priority();
    // tie-breaker: faster vehicle considered slightly higher priority
    return a.getSpeed() < b.getSpeed();
}
