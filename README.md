# 🍄 SUPER MARIO 🦋

## 📝 Description
This project is a simplified 2D platformer inspired by *Super Mario Bros.*, developed in C++. 

The game recreates classic platforming mechanics where the player controls Mario to jump across platforms, collect butterflies for points, and grab power-ups to fly or boost speed—all while dodging fireballs launched by red enemy butterflies.

---

## ✨ Implementation Highlights

- **✅ Spatial Optimization (`finder.hh`)**
  - Efficiently tracks which game entities are currently visible on screen using a spatial grid system.
- **✅ Custom Pointer-Based Queue (`cua.hh`)**
  - A custom queue implemented with pointers where each node stores a `struct` recording Mario's performance during a single life (points earned, flowers collected, and flights performed).
  - Every time Mario loses a life, the stats for that life are pushed into the queue.
  - Includes a `paint` method to render the full per-life breakdown on the Game Over screen.
- **✅ Dynamic Projectile Management (`enemy.hh` / `enemy.cc`)**
  - Enemy fireballs are managed using a `std::list` of points (`Pt`), allowing efficient frame-by-frame vertical position updates and removal when projectiles collide with Mario or exit the screen boundaries.
- **✅ Custom Text & Number Rendering (`letters.hh` / `letters.cc`)**
  - Dedicated rendering functions to draw words, numbers, and end-of-game statistics directly onto the game window.

---

## 🎮 Gameplay Features

- **✅ Mario & Physics (`mario.hh` / `mario.cc`)**
  - Dynamic sprite switching depending on Mario's active state: normal, holding a flower (speed boost), or winged (flying).
  - Custom physics engine (`apply_physics_`) handling gravity, jumping, temporary flight, and horizontal acceleration.
- **✅ Butterflies 🦋 (`butterfly.hh` / `butterfly.cc`)**
  - Spawn randomly above platforms and award **1 point** when collected.
  - Three distinct movement patterns: vertical, horizontal, or static.
  - **Orange Butterflies:** In addition to awarding a point, they grant Mario temporary **flight** (80 frames), disabling gravity and allowing free vertical movement.
- **✅ Flowers 🌸 (`flower.hh` / `flower.cc`)**
  - Spawn on platforms and disappear upon collision.
  - Temporarily boost Mario's horizontal speed (50 frames) while updating his sprite to hold a flower.
- **✅ Red Enemy Butterflies 🔥 (`enemy.hh` / `enemy.cc`)**
  - Positioned above select platforms, periodically launching fireballs downward based on a private firing frequency.
  - Colliding with a fireball costs Mario one life.
- **✅ Lives System & Stats ❤️ (`lives.hh` / `lives.cc`)**
  - Continuously displayed on screen as heart sprites.
  - Mario loses a life if he falls off a platform or is hit by a fireball.
  - When lives reach `0`, the game transitions to a **Game Over** screen displaying the detailed statistics collected for each life.

---

## 🎯 Controls

| Action | Key |
| :--- | :--- |
| **Move Left / Right** | `←` / `→` |
| **Jump** | `SPACE` |
| **Fly Up / Down** *(while flying)* | `SPACE` / `↓` |
| **Pause** | `P` |
| **Exit** | `ESC` |

---

## 🛠️ Project Structure

```text
├── main.cc             # Entry point
├── game.[hh|cc]        # Main game loop and state management
├── mario.[hh|cc]       # Player mechanics, physics, and sprites
├── platform.[hh|cc]    # Platform logic and collision detection
├── butterfly.[hh|cc]   # Collectible butterflies (standard & flying)
├── flower.[hh|cc]      # Speed-boost flowers
├── enemy.[hh|cc]       # Red enemy butterflies and fireball projectiles
├── lives.[hh|cc]       # Lives counter and heart sprite rendering
├── cua.hh              # Custom pointer-based queue for per-life stats
├── finder.hh           # Spatial partitioning / grid optimization
├── letters.[hh|cc]     # On-screen text and number rendering
├── window.[hh|cc]      # Window management and rendering wrapper
├── geometry.hh         # 2D points and geometric primitives
├── utils.[hh|cc]       # Helper functions and sprite drawing
├── fenster.h           # Lightweight cross-platform GUI library
├── Makefile            # Build configuration
└── Doxyfile            # Doxygen documentation configuration
