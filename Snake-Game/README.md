# Snake Game (C++ Console)

A real-time Windows console Snake game implemented in C++ using custom linked-list data structures (Singly Linked List, Stack, and Queue).

---

## Project Overview

This project (`snake_game.cpp`) renders a 20×20 bordered game grid in the Windows terminal where the player controls a growing snake (`O` for head, `o` for body) to collect food (`F`) while avoiding walls and self-collisions.

## Main Features

- **Real-Time Controls:**
  - `W` — Move Up
  - `A` — Move Left
  - `S` — Move Down
  - `D` — Move Right
  - `U` — Undo last move (pops previous head position from the move-history stack)
  - `X` — Exit game
- **Score Tracking:** Increments the score each time the snake eats food.
- **Food Queue:** Pre-loads 3 food coordinates into a queue and spawns a new food item whenever one is eaten.
- **Collision Detection:** Ends the game if the snake hits the 20×20 boundary or its own body.

## Programming Concepts Demonstrated

- **Singly Linked List:** Snake body stored as linked `Node` elements with `head` and `tail` pointers (`insertAtHead()`, `deleteTail()`).
- **Stack (Linked List):** Move history stored in `StackNode` (`pushStack()`, `popStack()`) to support the `U` undo feature.
- **Queue (Linked List):** Food coordinates managed in `FoodNode` (`enqueueFood()`, `dequeueFood()`).
- **Non-Blocking Console I/O:** Uses `_kbhit()` and `_getch()` from `<conio.h>` for responsive keyboard input, and `Sleep(100)` from `<windows.h>` for game-loop timing.

## Technologies Used

- **Language:** C++
- **Libraries:** `<iostream>`, `<cstdlib>`, `<conio.h>`, `<windows.h>` (Windows-specific)

## How to Compile and Run

> **Platform Note:** This project uses `<conio.h>` and `<windows.h>`, so it is designed for **Windows**.

### Windows (MinGW / g++)
```bash
g++ snake_game.cpp -o snake_game.exe
.\snake_game.exe
```
