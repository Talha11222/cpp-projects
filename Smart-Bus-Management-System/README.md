# Smart Bus Management System

A menu-driven C++ console application demonstrating Object-Oriented Programming (OOP) principles for managing buses, drivers, passengers, and routes.

> **Note:** This folder also preserves `raffay.cpp`, a partial snippet containing `case 5` through `case 0` of the menu `switch` block from the original repository.

---

## Project Overview

The **Smart Bus Management System** (`oop_project.cpp`) allows users to register buses, drivers, passengers, and routes, link drivers and passengers to specific buses, inspect system-wide bus counts, and persist records to text files upon exiting.

## Main Features

- **Manage Entities:** Add up to 5 buses, 5 drivers, 5 passengers, and 5 routes (`MAX = 5`).
- **Assignments:** Assign a driver to a bus by index and add up to 10 passengers per bus.
- **Display Records:** View registered buses (including assigned driver and passenger list), drivers, passengers, and routes.
- **System Tracking:** Display total `Bus` instances in the system using a static counter.
- **Friend Inspection:** View a bus's model directly via a `friend` function (`viewBusModel`).
- **File Persistence:** On exit (`0`), saves records to `drivers.txt`, `passengers.txt`, and `buses.txt`.

## Programming Concepts Demonstrated

- **Abstraction:** Abstract base class `Person` with pure virtual functions `input()`, `display()`, and `saveToFile()`.
- **Inheritance & Polymorphism:** `Driver` and `Passenger` inherit from `Person` and override its virtual methods.
- **Encapsulation:** Private/protected data members (`busID`, `model`, `maxCapacity`, `driver`, `passengers`) accessed through class methods.
- **Composition & Aggregation:** `Route` composes a `Bus` object; `Bus` aggregates `Driver*` and `Passenger*` pointers.
- **Static Members:** `Bus::totalBuses` and `Bus::showTotalBuses()` track active `Bus` objects.
- **Const Correctness:** `const int maxCapacity` and `const` member functions (`display()`, `saveToFile()`, `getID()`).
- **Friend Function:** `viewBusModel(const Bus&)` accesses `Bus::model`.
- **File I/O:** Uses `std::ofstream` to write CSV-formatted data on exit.

## Technologies Used

- **Language:** C++
- **Standard Libraries:** `<iostream>`, `<fstream>`

## How to Compile and Run

### Windows (MinGW / g++)
```bash
g++ oop_project.cpp -o smart_bus.exe
.\smart_bus.exe
```

### Linux / macOS
```bash
g++ oop_project.cpp -o smart_bus
./smart_bus
```
