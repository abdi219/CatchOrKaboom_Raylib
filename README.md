cat > README.md << 'EOF'

# Catch It or Kaboom

---

## Overview

**Catch It or Kaboom** is a fun, arcade-style game built in **C++** using the Raylib library. Players control a mine cart to catch valuable resources while avoiding bombs and poison crystals. Points are earned by collecting resources, and the goal is to get the highest score before time runs out.

---

## Features

- Three difficulty modes: Easy, Medium, Hard
- Timer-based gameplay
- Dynamic resource falling system with different point values:
  - Bomb = -20
  - Poison Crystal = -10
  - Rock = 0
  - Coal = +2
  - Bronze = +3
  - Iron = +4
  - Silver = +7
  - Gold = +10
  - Emerald = +12
  - Ruby = +12
  - Diamond = +15
- Pause and restart functionality
- Best score tracking
- Background music and sound effects
- Animated graphics for an immersive experience

---

## Controls

| Key         | Action             |
| ----------- | ------------------ |
| Left Arrow  | Move cart left     |
| Right Arrow | Move cart right    |
| P           | Pause game         |
| R           | Resume game        |
| Backspace   | Return to menu     |
| E           | Select Easy mode   |
| M           | Select Medium mode |
| H           | Select Hard mode   |
| Y           | Confirm restart    |
| N           | Cancel restart     |

---

## Installation & Setup

1. Install Raylib: Follow the instructions for your platform at https://www.raylib.com/
2. Clone the repository:
   git clone https://github.com/yourusername/catch-it-or-kaboom.git
3. Compile the game:
   g++ main.cpp -o CatchIt -lraylib
4. Run the game:
   ./CatchIt

---

## Gameplay

- Easy Mode: 60s timer, slower falling resources
- Medium Mode: 60s timer, medium speed
- Hard Mode: 30s timer, faster resources and higher cart speed

Scoring Titles:

- 0–20 pts: Novice
- 21–50 pts: Miner
- 51–100 pts: Expert Miner
- 101+ pts: Master Catcher

---

## Author

Abdullah

---

## License

This project is open-source and free to use.
EOF
