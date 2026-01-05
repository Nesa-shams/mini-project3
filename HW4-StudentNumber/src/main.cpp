#include <iostream>
#include <vector>
#include <algorithm>

#include "Intersection.h"
#include "Car.h"
#include "Bus.h"
#include "EmergencyVehicle.h"
#include "TrafficLight.h"
#include "StopSign.h"
#include "SpeedLimitZone.h"

static void printTitle(const std::string& s) {
    std::cout << "\n========== " << s << " ==========\n";
}

int main() {
    // Scenario:
    // - Intersection with Red light + Speed limit 60 + Stop sign
    // - Car, Bus, EmergencyVehicle present
    // - Demonstrate: polymorphic rules, operator overloads, static, gridlock changes

    Intersection inter;

    auto* light = new TrafficLight(LightState::Red);
    inter.addRule(light);
    inter.addRule(new SpeedLimitZone(60));
    inter.addRule(new StopSign());

    auto* car = new Car(Vehicle::generateId(), "IR-11-AAA-123", 70);
    auto* bus = new Bus(Vehicle::generateId(), "IR-22-BUS-777", 50);
    auto* emg = new EmergencyVehicle(Vehicle::generateId(), "EMS-999", 90);

    inter.addVehicle(car);
    inter.addVehicle(bus);
    inter.addVehicle(emg);

    // Operator overloading: int + Vehicle
    15 + (*car);
    40 + (*bus);

    // Operator overloading: LightState == TrafficLight
    std::cout << "Is light red? " << ((LightState::Red == *light) ? "YES" : "NO") << "\n";

    // Operator overloading: Vehicle < Vehicle (priority comparison)
    std::cout << "Emergency has higher priority than Car? "
              << ((*car < *emg) ? "YES" : "NO") << "\n";

    printTitle("Before Step (Red light)");
    inter.printStatus();

    inter.step();

    printTitle("After Step (Red light)");
    inter.printStatus();

    // Change the traffic light state to GREEN and simulate again
    light->setState(LightState::Green);

    printTitle("Light turned GREEN");
    inter.step();
    inter.printStatus();

    // Additional mini-test: set Yellow and show behavior
    light->setState(LightState::Yellow);
    printTitle("Light turned YELLOW");
    inter.step();
    inter.printStatus();

    return 0;
}
