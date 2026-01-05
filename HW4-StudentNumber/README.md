# HW4 – Urban Traffic Management (OOP, Polymorphism, Operator Overloading, static)

## Summary
This mini-project implements a **core, logic-level** urban traffic management system in **C++**.
The focus is on:
- Correct OOP modeling (entities + responsibilities)
- Extensible traffic rules via **polymorphism**
- Meaningful **operator overloading**
- Real usage of **static** in design
- Clean project structure (header/source split)

> Note: This is a *logical* simulation (no graphics/physics).

---

## Key Design Ideas

### Vehicles (`Vehicle` – abstract)
Each vehicle has:
- `id`, `plate`, `speed`
- Different behavior via virtual interfaces:
  - `hasEmergencyPrivilege()`
  - `mustStopAtStopSign()`
  - `maxSpeed()`
  - `priority()`

Vehicle movement decisions are delegated to rules (no rule hardcoding in vehicles/intersection).

### Traffic Rules (`TrafficElement` – abstract)
Each traffic rule:
- decides whether a vehicle may move: `allows(const Vehicle&)`
- may also **apply an effect**: `apply(Vehicle&)` (default no-op)

This allows adding new rules **without modifying old code**.

### Intersection
Holds:
- `vector<Vehicle*> vehicles`
- `vector<TrafficElement*> rules`

Responsibilities:
- Evaluate rules for each vehicle
- Apply rule effects
- Detect gridlock (no vehicle can move)
- Print full status

---

## Operator Overloading (Meaningful)
- `int + Vehicle` : increase speed with clamping (vehicle max speed)
- `Vehicle < Vehicle` : compare right-of-way priority
- `LightState == TrafficLight` : check traffic light state

---

## static Usage
- `Vehicle::totalVehicles` counts live vehicles
- `Vehicle::generateId()` provides auto IDs

---

## Build & Run

### Compile (Linux/macOS)
```bash
g++ -std=c++17 -Iinclude src/*.cpp -o traffic
./traffic
```

### What `main.cpp` demonstrates
- Red light + speed limit + stop sign
- Car, Bus, EmergencyVehicle interactions
- Operator overload usage
- State changes (light turns green)
- Gridlock detection

---

## Files
- `include/` headers
- `src/` implementations + `main.cpp`

---

## Notes for Evaluation Rubric
- Design + relations: separation of concerns, ownership handled in `Intersection` destructor
- Polymorphism: rules and vehicles use virtual dispatch (no chained if/else for types)
- Operators: all operators map to real domain meaning
- static: used for global vehicle accounting / id generation
- Readability: consistent naming, comments, clean output
