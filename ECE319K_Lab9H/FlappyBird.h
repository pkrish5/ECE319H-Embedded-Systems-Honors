// FlappyBird.h
// Runs on MSPM0G3507
// Flappy Bird game implementation
// Last Modified: 1/16/2024

#ifndef FLAPPYBIRD_H
#define FLAPPYBIRD_H

#include <stdint.h>
#include "../inc/ST7735.h"
#include "../inc/Clock.h"
#include "../inc/LaunchPad.h"
#include "../inc/Timer.h"
#include "../inc/SlidePot.h"
#include "../inc/DAC5.h"
#include "SmallFont.h"
#include "LED.h"
#include "Switch.h"
#include "Sound.h"
#include "images/images.h"

// Game states
typedef enum {
    START_MENU,
    IN_GAME,
    PAUSED,
    GAME_OVER,
    SETTINGS
} GameState_t;

// Language options
typedef enum {
    ENGLISH,
    SPANISH,
    PORTUGUESE,
    FRENCH
} Language_t;

// Bird animation states
typedef enum {
    BIRD_UPFLAP,
    BIRD_MIDFLAP,
    BIRD_DOWNFLAP
} BirdAnimation_t;

// Bird structure
typedef struct {
    int16_t x;
    int16_t y;
    int16_t velocity;
    uint8_t width;
    uint8_t height;
    BirdAnimation_t animationState;
    uint32_t animationCounter;
} Bird_t;

// Pipe structure
typedef struct {
    int16_t x;
    int16_t gapY;
    uint8_t gapHeight;
    uint8_t width;
    uint8_t passed;
} Pipe_t;

// Game settings structure
typedef struct {
    uint8_t volume;
    Language_t language;
    uint32_t highScore;
} GameSettings_t;

// Function prototypes
void FlappyBird_Init(void);
void FlappyBird_Run(void);
void FlappyBird_HandleInput(uint32_t switchState);
void FlappyBird_Update(void);
void FlappyBird_Draw(void);
void FlappyBird_CheckCollision(void);
void FlappyBird_Reset(void);
void FlappyBird_ShowStartMenu(void);
void FlappyBird_ShowGameOver(void);
void FlappyBird_ShowSettings(void);
void FlappyBird_SaveSettings(void);
void FlappyBird_LoadSettings(void);

// External variables
extern GameState_t gameState;
extern Bird_t bird;
extern Pipe_t pipes[];
extern uint32_t score;
extern uint32_t highScore;
extern GameSettings_t settings;
extern uint32_t selectedOption;

#endif /* FLAPPYBIRD_H */ 