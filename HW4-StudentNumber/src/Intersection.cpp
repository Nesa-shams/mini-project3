#include "Intersection.h"

Intersection::~Intersection() {
    // As requested: raw pointers; Intersection owns and deletes them.
    for (auto* v : vehicles) delete v;
    for (auto* r : rules) delete r;
}

void Intersection::addVehicle(Vehicle* v) {
    vehicles.push_back(v);
}

void Intersection::addRule(TrafficElement* rule) {
    rules.push_back(rule);
}

bool Intersection::canVehicleMove(const Vehicle& v) const {
    for (const auto* rule : rules) {
        if (!v.canMove(*rule)) return false;
    }
    return true;
}

void Intersection::applyRulesTo(Vehicle& v) const {
    // Apply effects without knowing the concrete type of rules.
    for (const auto* rule : rules) rule->apply(v);
}

void Intersection::step() {
    // First apply rule effects (e.g., speed clamping), then decide movement.
    for (auto* v : vehicles) {
        applyRulesTo(*v);
        if (canVehicleMove(*v)) {
            v->move();
        } else {
            // If not allowed, vehicle stops (logical stop)
            v->setSpeed(0);
        }
    }
}

bool Intersection::isGridlock() const {
    if (vehicles.empty()) return false;
    for (const auto* v : vehicles) {
        if (canVehicleMove(*v)) return false;
    }
    return true;
}

void Intersection::printStatus() const {
    std::cout << "=== Intersection Status ===\n";
    std::cout << "Total Vehicles (static): " << Vehicle::getTotalVehicles() << "\n\n";

    std::cout << "Rules:\n";
    for (const auto* r : rules) {
        std::cout << " - ";
        r->printRule();
        std::cout << "\n";
    }

    std::cout << "\nVehicles:\n";
    for (const auto* v : vehicles) {
        std::cout << " - ";
        v->printStatus();
        std::cout << " | canMoveNow=" << (canVehicleMove(*v) ? "YES" : "NO") << "\n";
    }

    std::cout << "\nGridlock: " << (isGridlock() ? "YES" : "NO") << "\n";
    std::cout << "===========================\n";
}
