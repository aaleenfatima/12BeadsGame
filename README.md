# 12 Bead Game - SFML Strategy Board Game

A two-player turn-based board game built with SFML where players move colored beads on a 6x6 grid, aiming to create a line of 4 beads of their color.

# Developers
- Aaleen Fatima
- Mariyam Akram

## Features

- **2-Player Gameplay** – Red vs Green, turn-based
- **Coin Toss** – Determines who plays first
- **Movement Rules** – Slide to adjacent empty cell OR jump over 1 bead (removing the jumped bead)
- **Win Condition** – First to get 4 beads in a row (horizontal, vertical, or diagonal)
- **Keyboard Controls** – Arrow keys + Q/E/A/D for diagonal moves
- **Mouse Support** – Click to select beads
- **Save/Load System** – Press R to save, S to load game state
- **Background Music** – Plays during game

## Controls

| Key | Action |
|-----|--------|
| ← → ↑ ↓ | Move horizontally/vertically |
| Q | Move top-left diagonal |
| E | Move top-right diagonal |
| A | Move bottom-left diagonal |
| D | Move bottom-right diagonal |
| R | Save current game |
| S | Load saved game |
| ESC | Exit |

## Requirements

- SFML 2.5+
- C++11 or higher
- Audio file: `sunflowe.mp3`
- Font file: `fontgame.ttf`

## Assets Required

| File | Purpose |
|------|---------|
| `start.png` | Start screen background |
| `gameboardfinal.png` | Game board background |
| `greenfinal.png` | Green bead texture |
| `redfinal.png` | Red bead texture |
| `circle.png` | Selection highlight |
| `fontgame.ttf` | Text font |
| `sunflowe.mp3` | Background music |

## How to Build & Run

```bash
g++ -std=c++11 gamecode.cpp -o beadgame -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
./beadgame
