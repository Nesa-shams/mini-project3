#pragma once
#include <string>
#include <iostream>

class TrafficElement;

/**
 * @brief Abstract base class for all vehicles in the system.
 *
 * Each Vehicle is an independent entity with its own state (id/plate/speed),
 * and it interacts with traffic rules (TrafficElement) via polymorphism.
 */
class Vehicle {
protected:
    int id;
    std::string plate;
    int speed;

    // Required: static usage
    static int totalVehicles;
    static int nextAutoId;

public:
    Vehicle(int id, std::string plate, int speed = 0);
    virtual ~Vehicle();

    int getId() const { return id; }
    const std::string& getPlate() const { return plate; }
    int getSpeed() const { return speed; }

    void setSpeed(int s);
    void increaseSpeed(int delta);

    static int getTotalVehicles() { return totalVehicles; }
    static int generateId() { return nextAutoId++; }

    // Capability/identity hooks for rules (avoid RTTI / type-switching in rules)
    virtual bool hasEmergencyPrivilege() const { return false; }
    virtual bool mustStopAtStopSign() const { return true; }

    // Vehicle-specific constraints
    virtual int maxSpeed() const = 0;
    virtual int priority() const = 0;

    // Required API
    virtual bool canMove(const TrafficElement& element) const = 0;
    virtual void move();               // logical move (no physics)
    virtual void printStatus() const;

    // Operator overloading requirements
    friend Vehicle& operator+(int delta, Vehicle& v);          // int + Vehicle
    friend bool operator<(const Vehicle& a, const Vehicle& b); // Vehicle < Vehicle
};
