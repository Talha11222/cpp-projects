# C++ Projects

A collection of C++ console projects demonstrating Object-Oriented Programming (OOP), custom data structures, file handling, and interactive console applications.

---

## Projects

| Project | Description | Key Concepts |
| :--- | :--- | :--- |
| [Smart Bus Management System](./Smart-Bus-Management-System) | Menu-driven system for managing buses, drivers, passengers, routes, and file exports. | Abstraction, Inheritance, Polymorphism, Composition, Static Members, Friend Functions, File I/O |
| [Snake Game](./Snake-Game) | Real-time Windows console Snake game with an undo-move feature and queued food spawning. | Singly Linked List, Stack, Queue, Non-blocking Console I/O |
| [Inventory Tracking System](./Inventory-Tracking-System) | Dual-role Admin & Customer Online Shopping System with inventory management, cart discounts, wallet checkout, and persistent storage. | Abstraction, Inheritance, Polymorphism, Encapsulation, Friend Functions, File I/O |

---

## Repository Structure

```text
cpp-projects/
├── Smart-Bus-Management-System/
│   ├── oop_project.cpp
│   ├── raffay.cpp
│   └── README.md
├── Snake-Game/
│   ├── snake_game.cpp
│   └── README.md
├── Inventory-Tracking-System/
│   ├── inventory_tracking.cpp
│   └── README.md
├── .gitignore
└── README.md
```

---

## Getting Started

Each project has its own `README.md` with detailed feature descriptions and compilation instructions. In general, you can compile any project with `g++`:

```bash
g++ <source_file>.cpp -o <output_name>
```

> **Note:** [Snake-Game](./Snake-Game) uses `<conio.h>` and `<windows.h>` and requires Windows to compile and run.
