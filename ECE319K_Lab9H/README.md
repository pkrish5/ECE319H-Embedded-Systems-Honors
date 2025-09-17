# Flappy Bird for MSPM0G3507

This project implements a Flappy Bird game for the MSPM0G3507 microcontroller using the ST7735 LCD display.

## Game Features

- Classic Flappy Bird gameplay with scrolling pipes
- Multiple language support (English, Spanish, Portuguese, French)
- Volume control via slide pot
- High score tracking
- Game states: Start Menu, In Game, Paused, Game Over, Settings

## Controls

- **PB12**: Bird "flap" (move up)
- **PB16**: Pause button / Settings menu
- **PB17**: Start game / Restart / Select option
- **PB18**: SlidePot for volume control

## LED Indicators

- **Green LED (PA26)**: Game is running
- **Yellow LED (PA27)**: Game is paused
- **Red LED (PA24)**: Bird has died (collision)

## Game States

### Start Menu
- Shows "Flappy Bird" title
- Shows "Press Start to Begin"
- Shows High Score from last run
- Press Start to begin game
- Press Pause to enter settings

### In Game
- Bird moves up and down based on gravity and flap input
- Pipes scroll from right to left
- Score increases when passing pipes
- Press Pause to pause game

### Paused
- Shows "PAUSED" text
- Press Pause to resume game

### Game Over
- Shows "Game Over" text
- Shows current score and high score
- Press Start to restart game
- Press Pause to return to main menu

### Settings
- Volume control (controlled via SlidePot)
- Language selection
- Press Start to cycle through language options
- Press Pause to return to main menu

## Implementation Details

The game is implemented using the following components:

- **ST7735 LCD Display**: For rendering the game graphics
- **TimerG12**: For game engine timing (30 Hz)
- **SysTick**: For sound playback
- **DAC5**: For sound output
- **SlidePot**: For volume control
- **Switch**: For user input
- **LED**: For game state indication

## Files

- **Lab9HMain.cpp**: Main entry point and initialization
- **FlappyBird.h/cpp**: Core game logic and rendering
- **TimerG12.h/cpp**: Timer initialization for game engine
- **Switch.h/cpp**: Switch input handling
- **LED.h/cpp**: LED control
- **Sound.h/cpp**: Sound playback
- **SmallFont.h/cpp**: Font rendering for score display

## Building and Running

1. Open the project in Code Composer Studio
2. Build the project
3. Connect the MSPM0G3507 board
4. Run the project

## Credits

This project was created for ECE319K Lab 9H at the University of Texas at Austin. 