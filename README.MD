# 🏈 EA Sports College Football : Immersive Player Cam

> **Feature developed as part of the EA Junior Software Engineer program.**  
> Adds a first-person / over-the-shoulder camera mode that locks onto a single athlete and dynamically follows them through every play.

---

## 📋 Table of Contents

- [Feature Overview](#feature-overview)
- [System Architecture](#system-architecture)
- [File Structure](#file-structure)
- [Class Reference](#class-reference)
- [Build & Run](#build--run)
- [Bug Fix — Inventory System](#bug-fix--inventory-system-task4cpp)
- [Design Notes](#design-notes)

---

## 🎮 Feature Overview

The **Immersive Player Cam Mode** lets users switch from the traditional broadcast camera to a tight, athlete-focused perspective during live gameplay.

| Mode | Description |
|------|-------------|
| `THIRD_PERSON` | Over-the-shoulder, default cam mode |
| `FIRST_PERSON` | Full immersion; limited peripheral vision |

**Supported positions:** QB · WR · RB · LB · DB

Key highlights:
- **1 RTT switching** — toggle cam on/off mid-play without interrupting game flow
- **Position-specific HUD** — QBs see route trees & defensive reads; WRs see timing cues
- **Awareness system** — limited FOV simulates real pressure and forces better decision-making
- **Integrates with** Road to Glory and Dynasty modes

---

## 🏗️ System Architecture

```
GameEngine
  ├── PlayerCamController
  │     ├── Camera               ← tracks & renders player view
  │     └── Player*              ← non-owning reference
  ├── InputHandler               ← captures & maps controller input
  └── AwarenessSystem            ← FOV + pressure simulation

PositionUI                       ← standalone HUD overlay system
  └── Player*                    ← reads position for hints
```

**Ownership model:**  
`GameEngine` owns all top-level subsystems via raw pointers (`new` in constructor).  
`PlayerCamController` owns its `Camera`; it holds a non-owning `Player*` that lives in the game world.

---

## 📁 File Structure

```
PlayerCam/
├── PlayerCamSystem.h          ← class declarations (all 7 classes)
├── PlayerCamSystem.cpp        ← method implementations
├── task4.cpp                  ← inventory system bug fix
└── README.md                  ← you are here
```

---

## 🧩 Class Reference

| Class | Owns | Key Methods |
|-------|------|-------------|
| `GameEngine` | `PlayerCamController*`, `InputHandler*`, `AwarenessSystem*` | `updateGame()`, `syncSystems()` |
| `PlayerCamController` | `Camera*` | `enableCam()`, `disableCam()`, `switchMode()`, `update()` |
| `Camera` | — | `followPlayer(const Player*)`, `updateView()` |
| `Player` | — | `move()`, `performAction()`, `getPosition()` |
| `InputHandler` | — | `captureInput()`, `mapControls(Player*)` |
| `PositionUI` | — | `updateUI(const Player*)`, `showHints()` |
| `AwarenessSystem` | — | `calculateAwareness(const Player*)`, `updateVision()` |

---

## 🔨 Build & Run

### Requirements
- C++17 or later
- Any standard compiler: `g++`, `clang++`, MSVC

### Compile

```bash
g++ -std=c++17 -Wall -o playercam PlayerCamSystem.cpp
```

### Example usage (in main.cpp)

```cpp
#include "PlayerCamSystem.h"

int main() {
    GameEngine engine;

    Player* qb = new Player("Trevor", "QB");
    engine.camController->enableCam(qb);
    engine.camController->switchMode("FIRST_PERSON");

    // Game loop
    for (int i = 0; i < 5; i++) {
        engine.updateGame();
    }

    engine.camController->disableCam();
    delete qb;
    return 0;
}
```

---

## 🐛 Bug Fix — Inventory System (`task4.cpp`)

### The Problem

Items removed from the inventory were left with `quantity = 0` instead of being fully erased. Dead entries accumulated in the list.

### Root Cause

```cpp
//  BEFORE : never removes the entry
items[i].quantity--;  // drops to 0 but stays in array
```

### The Fix

```cpp
//  AFTER : erase when quantity hits 0
it->quantity--;
if (it->quantity <= 0) {
    items.erase(it);  // gone for real
    return;
}
```

### Cleanup: C-Array → `std::vector`

| C-Style Array | `std::vector` |
|---------------|---------------|
| Fixed size, no `.erase()` | Dynamic size, `.erase()` built-in |
| Manual bounds checking | Iterator-safe operations |
| Buffer overflow risk | Bounds-checked with `.at()` |

---

## 📐 Design Notes

### Why C++?
Game engines target 60–120 fps. C++ compiles to native machine code, giving fine-grained control over memory layout and minimizing per-frame overhead that interpreted languages like Python introduce.

### Why these access modifiers?
- **`private`** for all state (`isActive`, `cameraMode`, `posX/Y/Z`) — external code cannot corrupt camera state directly.
- **`public`** only for intentional interface points (`enableCam`, `update`, `getPosition`).
- **`const` getters** (`getPosition() const`) expose read-only access without exposing a setter.

### SOLID principles applied
- **Single Responsibility**  each class owns one concern (Camera tracks position, AwarenessSystem tracks FOV, PositionUI renders HUD).
- **Open/Closed**  new camera modes can extend `switchMode()` without modifying core logic.
- **Dependency Inversion**  `GameEngine` references subsystems through their own types, making them swappable.

---

*EA Sports College Football · Immersive Player Cam Feature · 2025*