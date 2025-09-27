# 🎮 Breakout Game

A classic Breakout arcade game implemented in C using the Raylib graphics library. Break all the bricks with your paddle and ball while keeping the ball in play!

![Breakout Game](https://img.shields.io/badge/Game-Breakout-blue) ![Language](https://img.shields.io/badge/Language-C-orange) ![Library](https://img.shields.io/badge/Library-Raylib-green) ![Platform](https://img.shields.io/badge/Platform-Cross--Platform-purple)

## ✨ Features

- **Classic Gameplay**: Traditional breakout mechanics with paddle, ball, and destructible bricks
- **Multiple Lives**: Start with 3 lives - lose one when the ball goes off screen
- **Progressive Difficulty**: Ball speed increases as you hit the paddle
- **Colorful Bricks**: 5 rows of different colored bricks to break
- **Score System**: Earn 10 points for each brick destroyed
- **Audio System**: 
  - Background music for menu and gameplay
  - Sound effects for paddle hits, brick breaks, and game events
- **Input Support**:
  - Keyboard controls (Arrow keys)
  - Full gamepad/controller support
- **Game States**: 
  - Main menu with navigation
  - Controls screen
  - Gameplay with countdown
  - Game over screen
  - Victory screen
- **Visual Polish**: Smooth animations and responsive UI

## 🎯 How to Play

### Objective
Break all the bricks on screen using the ball and paddle. Don't let the ball fall off the bottom of the screen!

### Controls

#### Keyboard
- `←` / `→` - Move paddle left/right
- `↑` / `↓` - Navigate menu
- `Enter` - Select menu option

#### Gamepad/Controller
- `Left Stick` / `D-Pad` - Move paddle and navigate menu
- `A Button` - Select menu option
- `Right Stick` - Alternative menu navigation

## 🛠️ Installation & Setup

### Prerequisites
- CMake (version 3.10 or higher)
- C compiler (GCC, Clang, or MSVC)
- [Raylib](https://www.raylib.com/) library

### Building from Source

1. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/breakout.git
   cd breakout
   ```

2. **Install Raylib** (if not already installed)
   - **Linux (Ubuntu/Debian)**:
     ```bash
     sudo apt-get install libraylib-dev
     ```
   - **macOS** (with Homebrew):
     ```bash
     brew install raylib
     ```
   - **Windows**: Download from [Raylib releases](https://github.com/raysan5/raylib/releases)

3. **Build the project**
   ```bash
   chmod +x run.sh
   ./run.sh
   ```
   
   Or manually:
   ```bash
   cmake -B build
   cmake --build build
   ./build/breakout
   ```

## 📁 Project Structure

```
breakout/
├── src/
│   ├── main.c          # Main game loop and state management
│   ├── game.c/.h       # Core gameplay logic
│   ├── menu.c/.h       # Menu system and UI
│   └── audio.c/.h      # Audio management
├── assets/
│   ├── sounds/         # Sound effects (.wav files)
│   └── music/          # Background music (.wav files)
├── build/              # Build output directory
├── CMakeLists.txt      # Build configuration
├── run.sh              # Build and run script
└── README.md          # This file
```

## 🎵 Audio Assets

The game includes various audio files for an immersive experience:

### Sound Effects
- `paddlehit.wav` - Ball hitting paddle
- `brickbreak.wav` - Brick destruction
- `lifelost.wav` - Life lost notification
- `gameover.wav` - Game over sound
- `gamewon.wav` - Victory sound
- `menuselect.wav` - Menu navigation

### Music
- `mainmenu.wav` - Menu background music
- `gameplay.wav` - In-game background music

## 🎮 Game Mechanics

- **Ball Physics**: The ball bounces off walls, paddle, and bricks with realistic physics
- **Paddle Impact**: Ball direction changes based on where it hits the paddle
- **Speed Progression**: Ball speed increases slightly each time it hits the paddle (up to a maximum)
- **Collision Detection**: Precise circle-rectangle collision detection for ball-brick interactions
- **Lives System**: Start with 3 lives, lose one when ball goes off screen
- **Win Condition**: Break all 50 bricks (5 rows × 10 columns)

## 🔧 Technical Details

- **Language**: C
- **Graphics Library**: Raylib
- **Build System**: CMake
- **Target FPS**: 60 FPS
- **Resolution**: 1000×800 pixels
- **Anti-aliasing**: 4X MSAA enabled


## 🤝 Contributing

Contributions are welcome! Feel free to:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add some amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 👨‍💻 Author

**Ankit Dwivedi**

- GitHub: [@dwivedi-ai](https://github.com/dwivedi-ai)
- Feel free to reach out if you have any questions or suggestions!

## 🙏 Acknowledgments

- [Raylib](https://www.raylib.com/) - Amazing C library for game development
- Classic Atari Breakout - Original game inspiration
- The game development community for resources and inspiration

---

*Enjoy breaking those bricks! 🧱💥*