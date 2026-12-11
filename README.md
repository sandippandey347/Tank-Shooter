# Tank Shooter

A 2D top-down tank shooter built from scratch in C++ using SFML 3. Drive your tank, aim with an independently rotating turret, and survive waves of enemies.

## Features

- Tank sprites with independent turret rotation
- Player and enemy bullets
- Wave-based enemy system
- Obstacles in the arena
- On-screen HUD
- Explosion animations
- Sound effects and background music
- Object-oriented design, split into one class per component

## Controls

| Action     | Input |
|------------|-------|
| Move       | W A S D |
| Aim turret | Mouse Position |
| Shoot      | Left mouse button |

## Technologies Used

- C++17
- SFML 3 (Graphics, Window, Audio, System)
- MSYS2 UCRT64 (GCC)

## Folder Structure

```
Tank Shooter/
├── ASSESTS/
│   ├── export_folder/     # sprite sheets
│   ├── fonts/             # HUD font
│   └── sounds/            # music and sound effects
├── main.cpp               # entry point
├── game.h / .cpp          # game loop and overall state
├── player.h / .cpp        # player tank
├── enemy.h / .cpp         # enemy behaviour
├── bullet.h / .cpp        # player bullets
├── enemybullet.h / .cpp   # enemy bullets
├── obstacle.h / .cpp      # obstacles
├── explosion.h / .cpp     # explosion animation
├── .gitignore
└── README.md
