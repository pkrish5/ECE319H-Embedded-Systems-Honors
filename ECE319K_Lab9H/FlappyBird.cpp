// FlappyBird.cpp
// Runs on MSPM0G3507
// Flappy Bird game implementation
// Last Modified: 1/16/2024

#include <stdio.h>
#include <stdint.h>
#include <ti/devices/msp/msp.h>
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
#include "FlappyBird.h"

// External declarations
extern uint32_t Random(uint32_t n);
extern SlidePot Sensor;

// Game constants
#define SCREEN_WIDTH 160
#define SCREEN_HEIGHT 128
#define BIRD_WIDTH 16
#define BIRD_HEIGHT 12
#define PIPE_WIDTH 20
#define PIPE_GAP_HEIGHT 40
#define PIPE_SPEED 2
#define GRAVITY 1
#define FLAP_STRENGTH -5
#define PIPE_SPAWN_INTERVAL 60
#define PIPE_COUNT 3

// Brighter colors 
#define BRIGHT_YELLOW ST7735_Color565(255, 255, 0)  
#define BRIGHT_GREEN ST7735_Color565(0, 255, 0)     
#define BRIGHT_BLUE ST7735_Color565(0, 0, 255)      
#define BRIGHT_RED ST7735_Color565(255, 0, 0)       
#define BRIGHT_WHITE ST7735_Color565(255, 255, 255) 
#define BRIGHT_BLACK ST7735_Color565(0, 0, 0)      

// Game variables
GameState_t gameState = START_MENU;
Bird_t bird;
Pipe_t pipes[PIPE_COUNT];
uint32_t score = 0;
uint32_t highScore = 0;
GameSettings_t settings = {10, ENGLISH, 0};
uint32_t pipeSpawnCounter = 0;
uint32_t lastSwitchState = 0;
uint32_t lastFlapState = 0;
uint32_t lastPauseState = 0;
uint32_t lastStartState = 0;
uint32_t gameUpdateCounter = 0;
uint32_t musicCounter = 0;
uint32_t selectedOption = 0;
uint8_t startScreenDrawn = 0;
uint8_t gameOverScreenDrawn = 0;
uint8_t settingsScreenDrawn = 0;
uint8_t lastSelectedOption = 0;  // Track selection changes

// Text strings for different languages
const char* FLAPPY_BIRD_EN = "Flappy Bird";
const char* FLAPPY_BIRD_ES = "P\xA1jaro Saltar\xA1n";
const char* FLAPPY_BIRD_PT = "P\xA0ssaro Pulo";
const char* FLAPPY_BIRD_FR = "Oiseau Sautant";

const char* PRESS_START_EN = "Press Start";
const char* PRESS_START_ES = "Presione Inicio";
const char* PRESS_START_PT = "Pressione Iniciar";
const char* PRESS_START_FR = "Appuyez sur D\x82marrer";

const char* HIGH_SCORE_EN = "High Score:";
const char* HIGH_SCORE_ES = "Puntuaci\xA2n Alta:";
const char* HIGH_SCORE_PT = "Pontua\xA7\xA3o Alta:";
const char* HIGH_SCORE_FR = "Score \x82lev\x82:";

const char* GAME_OVER_EN = "Game Over";
const char* GAME_OVER_ES = "Juego Terminado";
const char* GAME_OVER_PT = "Fim de Jogo";
const char* GAME_OVER_FR = "Partie Termin";

const char* RESTART_EN = "Start: Restart";
const char* RESTART_ES = "Inicio: Reiniciar";
const char* RESTART_PT = "Iniciar: Reiniciar";
const char* RESTART_FR = "D\x82marrer: Recommencer";

const char* MENU_EN = "Pause: Menu";
const char* MENU_ES = "Pausa: Men\xA3";
const char* MENU_PT = "Pausa: Menu";
const char* MENU_FR = "Pause: Menu";

const char* SETTINGS_EN = "Settings";
const char* SETTINGS_ES = "Configuraci\xA2n";
const char* SETTINGS_PT = "Configura\xA7\xA3o";
const char* SETTINGS_FR = "Param\x8Atres";

const char* VOLUME_EN = "Volume:";
const char* VOLUME_ES = "Volumen:";
const char* VOLUME_PT = "Volume:";
const char* VOLUME_FR = "Volume:";

const char* LANGUAGE_EN = "Language:";
const char* LANGUAGE_ES = "Idioma:";
const char* LANGUAGE_PT = "Idioma:";
const char* LANGUAGE_FR = "Langue:";

const char* ENGLISH_EN = "English";
const char* SPANISH_EN = "Spanish";
const char* PORTUGUESE_EN = "Portuguese";
const char* FRENCH_EN = "French";

// Function to get text based on current language
const char* GetText(const char* en, const char* es, const char* pt, const char* fr) {
    switch (settings.language) {
        case ENGLISH:
            return en;
        case SPANISH:
            return es;
        case PORTUGUESE:
            return pt;
        case FRENCH:
            return fr;
        default:
            return en;
    }
}

// Initialize the game
void FlappyBird_Init(void) {
   
    ST7735_SetRotation(3); 
    
    // Initialize bird
    bird.x = 40;
    bird.y = SCREEN_HEIGHT / 2;
    bird.velocity = 0;
    bird.width = BIRD_WIDTH;
    bird.height = BIRD_HEIGHT;
    bird.animationState = BIRD_MIDFLAP;
    bird.animationCounter = 0;
    
    // Initialize pipes with random gaps
    for (int i = 0; i < PIPE_COUNT; i++) {
        pipes[i].x = SCREEN_WIDTH + (i * (SCREEN_WIDTH / PIPE_COUNT));
        pipes[i].gapY = 30 + Random(SCREEN_HEIGHT - PIPE_GAP_HEIGHT - 60); // Random gap position
        pipes[i].gapHeight = PIPE_GAP_HEIGHT;
        pipes[i].width = PIPE_WIDTH;
        pipes[i].passed = 0;
    }
    
    // Load settings
    FlappyBird_LoadSettings();
    
    // Initialize game
    gameState = START_MENU;
    score = 0;
    pipeSpawnCounter = 0;
    gameUpdateCounter = 0;
    musicCounter = 0;
    
    // Initialize LED
   
    IOMUX->SECCFG.PINCM[PA26INDEX] = (uint32_t)0x00000081; // Green LED
    IOMUX->SECCFG.PINCM[PA27INDEX] = (uint32_t)0x00000081; // Yellow LED
    IOMUX->SECCFG.PINCM[PB24INDEX] = (uint32_t)0x00000081; // Red LED
    
    // Enable output for LED 
    GPIOA->DOE31_0 |= (1<<26) | (1<<27); // Enable PA26 and PA27 outputs
    GPIOB->DOE31_0 |= (1<<24);           // Enable PB24 output
    
    // Turn on all LEDs
    GPIOA->DOUTSET31_0 = (1<<26) | (1<<27); // Turn on PA26 (Green) and PA27 (Yellow) LEDs
    GPIOB->DOUTSET31_0 = (1<<24);           // Turn on PB24 (Red) LED
}

// Main game loop
void FlappyBird_Run(void) {
    while (1) {
        // Handle input in all states
        FlappyBird_HandleInput(Switch_In());
        
        switch (gameState) {
            case START_MENU:
                if (!startScreenDrawn) {
                    FlappyBird_ShowStartMenu();
                    startScreenDrawn = 1;
                }
                break;
            case IN_GAME:
                startScreenDrawn = 0;
                gameOverScreenDrawn = 0;
                settingsScreenDrawn = 0;
                FlappyBird_Update();
                FlappyBird_Draw();
                break;
            case SETTINGS:
                if (!settingsScreenDrawn || lastSelectedOption != selectedOption) {
                    FlappyBird_ShowSettings();
                    settingsScreenDrawn = 1;
                    lastSelectedOption = selectedOption;
                }
                break;
            case GAME_OVER:
                if (!gameOverScreenDrawn) {
                    FlappyBird_ShowGameOver();
                    gameOverScreenDrawn = 1;
                }
                break;
        }
        Clock_Delay1ms(50);
    }
}

// Update game state
void FlappyBird_Update(void) {
    if (gameState != IN_GAME) {
        return;
    }
    
    // Update bird position
    bird.velocity += GRAVITY;
    bird.y += bird.velocity;
    
    // Update bird animation 
    bird.animationCounter++;
    if (bird.animationCounter >= 5) { 
        bird.animationCounter = 0;
        
        if (bird.velocity < -2) {
            bird.animationState = BIRD_UPFLAP;
        } else if (bird.velocity > 2) {
            bird.animationState = BIRD_DOWNFLAP;
        } else {
            bird.animationState = BIRD_MIDFLAP;
        }
    }
    
    // Check for collisions with top and bottom of screen
    if (bird.y < 0) {
        bird.y = 0;
        bird.velocity = 0;
    }
    if (bird.y + bird.height > SCREEN_HEIGHT) {
        bird.y = SCREEN_HEIGHT - bird.height;
        bird.velocity = 0;
    }
    
    // Update pipes
    for (int i = 0; i < PIPE_COUNT; i++) {
        pipes[i].x -= PIPE_SPEED;
        
        // Check if pipe is off screen
        if (pipes[i].x + pipes[i].width < 0) {
            // Reset pipe with new random gap
            pipes[i].x = SCREEN_WIDTH;
            pipes[i].gapY = 30 + Random(SCREEN_HEIGHT - PIPE_GAP_HEIGHT - 60); // New random gap position
            pipes[i].passed = 0;
        }
        
        // Check if bird pass pipe
        if (!pipes[i].passed && pipes[i].x + pipes[i].width < bird.x) {
            pipes[i].passed = 1;
            score++;
            
            Sound_Point();
            
            // Update high score
            if (score > highScore) {
                highScore = score;
                settings.highScore = highScore;
                FlappyBird_SaveSettings();
            }
        }
    }
    
    FlappyBird_CheckCollision();
    

}

void FlappyBird_Draw(void) {
    ST7735_DrawBitmap(0, SCREEN_HEIGHT-1, background, SCREEN_WIDTH, SCREEN_HEIGHT);
    ST7735_SetTextColor(BRIGHT_WHITE);
    
    // Draw bird sprite 
    const unsigned short* birdSprite;
    switch (bird.animationState) {
        case BIRD_UPFLAP:
            birdSprite = yellowbird_upflap;
            break;
        case BIRD_MIDFLAP:
            birdSprite = yellowbird_midflap;
            break;
        case BIRD_DOWNFLAP:
            birdSprite = yellowbird_downflap;
            break;
    }
    
    for(int y = 0; y < bird.height; y++) {
        for(int x = 0; x < bird.width; x++) {
            uint16_t color = birdSprite[((bird.height - 1 - y) * bird.width) + x];
            if(color != 0xFFFF) { 
                ST7735_DrawPixel(bird.x + x, bird.y + y, color);
            }
        }
    }
    
    // Draw pipes
    for (int i = 0; i < PIPE_COUNT; i++) {
        // Draw top pipe 
        for (int y = 0; y < pipes[i].gapY; y++) {
            for (int x = 0; x < pipes[i].width; x++) {
                int spriteY = 39 - (y % 40); 
                uint16_t color = pipe[spriteY * pipes[i].width + x];
                if (color != 0x0000) { 
                    ST7735_DrawPixel(pipes[i].x + x, y, color);
                }
            }
        }
        
        // Draw bottom pipe
        for (int y = pipes[i].gapY + pipes[i].gapHeight; y < SCREEN_HEIGHT; y++) {
            for (int x = 0; x < pipes[i].width; x++) {
                // Calculate the y position in the sprite
                int spriteY = (y - (pipes[i].gapY + pipes[i].gapHeight)) % 40;
                uint16_t color = pipe[spriteY * pipes[i].width + x];
                if (color != 0x0000) { 
                    ST7735_DrawPixel(pipes[i].x + x, y, color);
                }
            }
        }
    }
    
    // Draw score in the top left corner
    ST7735_SetCursor(5, 1);
    ST7735_OutString((char*)GetText("Score: ", "Puntos: ", "Pontos: ", "Score: "));
    char scoreStr[10];
    sprintf(scoreStr, "%d", score);
    ST7735_OutString(scoreStr);
    
    // Draw high score
    ST7735_SetCursor(5, 2);
    ST7735_OutString((char*)GetText("High: ", "Alto: ", "Alto: ", "Haut: "));
    sprintf(scoreStr, "%d", highScore);
    ST7735_OutString(scoreStr);
}

// Handle input
void FlappyBird_HandleInput(uint32_t switchState) {
    // Check for bird movement(PB12)
    if ((switchState & 0x01) && !(lastFlapState & 0x01)) {
        if (gameState == IN_GAME) {
            bird.velocity = FLAP_STRENGTH;
            bird.animationState = BIRD_UPFLAP;
            //Sound_Wing();
        }
    }
    lastFlapState = switchState;
    
    // Check for pause (PB16)
    if ((switchState & 0x02) && !(lastPauseState & 0x02)) {
        if (gameState == IN_GAME) {
            gameState = SETTINGS;
            selectedOption = 0;  
            lastSelectedOption = 0;  
            settingsScreenDrawn = 0; 
            GPIOA->DOUTCLR31_0 = (1<<26);
            GPIOA->DOUTSET31_0 = (1<<27); 
            //Sound_Hit();
        } else if (gameState == SETTINGS) {
            // Handle selection in settings menu
            switch (selectedOption) {
                case 0: // Resume Game
                    gameState = IN_GAME;
                    settingsScreenDrawn = 0;  // Reset for next time
                    GPIOA->DOUTCLR31_0 = (1<<27); 
                    GPIOA->DOUTSET31_0 = (1<<26);  
                    //Sound_Shoot();
                    break;
                case 1: // Restart Game
                    gameState = IN_GAME;
                    FlappyBird_Reset();
                    settingsScreenDrawn = 0;  // Reset for next time
                    GPIOA->DOUTCLR31_0 = (1<<27); 
                    GPIOA->DOUTSET31_0 = (1<<26);
                    //Sound_Shoot();
                    break;
                case 2: // Language Select
                    settings.language = (Language_t)((settings.language + 1) % 4);
                    settingsScreenDrawn = 0;  
                    break;
            }
        }
    }
    lastPauseState = switchState;
    
    // Check for start (PB17)
    if ((switchState & 0x04) && !(lastStartState & 0x04)) {
        if (gameState == START_MENU) {
            gameState = IN_GAME;
            FlappyBird_Reset();
            GPIOA->DOUTSET31_0 = (1<<26);
            startScreenDrawn = 0;
        } else if (gameState == GAME_OVER) {
            gameState = IN_GAME;
            FlappyBird_Reset();
            GPIOB->DOUTCLR31_0 = (1<<24);
            GPIOA->DOUTSET31_0 = (1<<26);
            gameOverScreenDrawn = 0;
        }
    }
    lastStartState = switchState;
    
    // Update menu selection based on slide pot (PB18)
    uint32_t potValue = Sensor.In();
    
    // Convert pot value to menu selection
        if (potValue < 1366) {
        selectedOption = 0; // Resume Game
    } else if (potValue < 2731) {
        selectedOption = 1; // Restart Game
    } else {
        selectedOption = 2; // Language Select
    }
    
    // refresh if selection changed
    if (selectedOption != lastSelectedOption) {
        settingsScreenDrawn = 0;
        lastSelectedOption = selectedOption;
    }
    
    
}

// Check for collisions
void FlappyBird_CheckCollision(void) {
    if (gameState == GAME_OVER) {
        return;
    }
    
    // Check for collisions with pipes
    for (int i = 0; i < PIPE_COUNT; i++) {
        // Check if bird is within pipe's x range
        if (bird.x + bird.width > pipes[i].x && bird.x < pipes[i].x + pipes[i].width) {
            // Get the current bird sprite
            const unsigned short* birdSprite;
            switch (bird.animationState) {
                case BIRD_UPFLAP:
                    birdSprite = yellowbird_upflap;
                    break;
                case BIRD_MIDFLAP:
                    birdSprite = yellowbird_midflap;
                    break;
                case BIRD_DOWNFLAP:
                    birdSprite = yellowbird_downflap;
                    break;
            }
            
            // Check each pixel in the bird sprite
            for (int y = 0; y < bird.height; y++) {
                for (int x = 0; x < bird.width; x++) {
                    if (birdSprite[y * bird.width + x] != 0xFFFF) { // If pixel is not transparent
                        int birdPixelX = bird.x + x;
                        int birdPixelY = bird.y + y;
                        
                        // Check collision with top pipe
                        if (birdPixelY < pipes[i].gapY) {
                            gameState = GAME_OVER;
                            Sound_Hit();
                            return;
                        }
                        
                        // Check collision with bottom pipe
                        if (birdPixelY > pipes[i].gapY + pipes[i].gapHeight) {
                            gameState = GAME_OVER;
                            Sound_Hit();
                            return;
                        }
                    }
                }
            }
        }
    }
}

// Reset the game
void FlappyBird_Reset(void) {
    // Reset drawing flags
    startScreenDrawn = 0;
    gameOverScreenDrawn = 0;
    settingsScreenDrawn = 0;
    lastSelectedOption = 0;
    
    // Reset bird
    bird.y = SCREEN_HEIGHT / 2;
    bird.velocity = 0;
    
    // Reset pipes with new random positions
    for (int i = 0; i < PIPE_COUNT; i++) {
        pipes[i].x = SCREEN_WIDTH + (i * (SCREEN_WIDTH / PIPE_COUNT));
        pipes[i].gapY = 30 + Random(SCREEN_HEIGHT - PIPE_GAP_HEIGHT - 60);
        pipes[i].passed = 0;
    }
    
    // Reset score
    score = 0;
}

// Show start menu
void FlappyBird_ShowStartMenu(void) {
    // Draw the background
    ST7735_DrawBitmap(0, SCREEN_HEIGHT-1, background, SCREEN_WIDTH, SCREEN_HEIGHT);
    
    // Calculate position to center the start screen overlay
    int overlayX = (SCREEN_WIDTH - 100) / 2;  
    int overlayY = SCREEN_HEIGHT/2 - 45;  
    
    for(int y = 0; y < 89; y++) {
        for(int x = 0; x < 100; x++) {
            uint16_t color = startScreenOverlay[((89 - 1 - y) * 100) + x];
            if(color != 0xFFFF) { // Skip white pixels
                ST7735_DrawPixel(overlayX + x, overlayY + y, color);
            }
        }
    }
}

// Show game over screen
void FlappyBird_ShowGameOver(void) {
    // Draw the background bitmap
    ST7735_DrawBitmap(0, SCREEN_HEIGHT-1, background, SCREEN_WIDTH, SCREEN_HEIGHT);
    ST7735_SetTextColor(BRIGHT_WHITE);
    
    // Calculate position to center 
    int gameOverX = (SCREEN_WIDTH - 100) / 2; 
    int gameOverY = 25;  

    // Draw game over sprite 
    for(int y = 0; y < 22; y++) {
        for(int x = 0; x < 100; x++) {
            uint16_t color = gameover[((22 - 1 - y) * 100) + x];
            if(color != 0xFFFF) { // Skip white pixels
                ST7735_DrawPixel(gameOverX + x, gameOverY + y, color);
            }
        }
    }
    
    // Draw score 
    ST7735_SetCursor(3, 6);  
    ST7735_OutString((char*)GetText("Score: ", "Puntos: ", "Pontos: ", "Score: "));
    char scoreStr[10];
    sprintf(scoreStr, "%d", score);
    ST7735_OutString(scoreStr);
    
    // Draw high score 
    ST7735_SetCursor(3, 8);  
    ST7735_OutString((char*)GetText(HIGH_SCORE_EN, HIGH_SCORE_ES, HIGH_SCORE_PT, HIGH_SCORE_FR));
    ST7735_OutString(" ");
    sprintf(scoreStr, "%d", highScore);
    ST7735_OutString(scoreStr);
    
    // Draw restart
    ST7735_SetCursor(3, 11);
    ST7735_OutString((char*)GetText(RESTART_EN, RESTART_ES, RESTART_PT, RESTART_FR));
    
    // Play game over sound
    musicCounter++;
    if (musicCounter >= 300) {
        musicCounter = 0;
        //Sound_Fastinvader3();
    }
}

// Show settings menu
void FlappyBird_ShowSettings(void) {
    ST7735_FillScreen(BRIGHT_BLACK);
    ST7735_SetTextColor(BRIGHT_WHITE);
    
    // Draw title
    ST7735_SetCursor(3, 1);
    ST7735_OutString((char*)GetText(SETTINGS_EN, SETTINGS_ES, SETTINGS_PT, SETTINGS_FR));
    
    // Draw Resume Game option
    if (selectedOption == 0) {
        ST7735_FillRect(3, 30, 150, 20, BRIGHT_BLUE);
    }
    ST7735_SetCursor(3, 4);
    ST7735_OutString((char*)GetText("Resume Game", "Continuar Juego", "Continuar Jogo", "Continuer Jeu"));
    
    // Draw Restart Game option
    if (selectedOption == 1) {
        ST7735_FillRect(3, 50, 150, 20, BRIGHT_BLUE);
    }
    ST7735_SetCursor(3, 6);
    ST7735_OutString((char*)GetText("Restart Game", "Reiniciar Juego", "Reiniciar Jogo", "Redémarrer Jeu"));
    
    // Draw Language option
    if (selectedOption == 2) {
        ST7735_FillRect(3, 70, 150, 20, BRIGHT_BLUE);
    }
    ST7735_SetCursor(3, 8);
    ST7735_OutString((char*)GetText(LANGUAGE_EN, LANGUAGE_ES, LANGUAGE_PT, LANGUAGE_FR));
    ST7735_OutString(": ");
    
    // Show current language
    switch (settings.language) {
        case ENGLISH:
            ST7735_OutString((char*)ENGLISH_EN);
            break;
        case SPANISH:
            ST7735_OutString((char*)SPANISH_EN);
            break;
        case PORTUGUESE:
            ST7735_OutString((char*)PORTUGUESE_EN);
            break;
        case FRENCH:
            ST7735_OutString((char*)FRENCH_EN);
            break;
    }
    
    // Draw navigation hints at the bottom with full words
    ST7735_SetCursor(3, 10);
    ST7735_OutString((char*)GetText("Slidepot: Navigate", "Deslizador: Navegar", "Potenciômetro: Navegar", "Pot à diapositives: Naviguer"));
    ST7735_SetCursor(3, 11);
    ST7735_OutString((char*)GetText("Pause: Select", "Pausa: Seleccionar", "Pausa: Selecionar", "Pause: Sélectionner"));
}

// Save settings
void FlappyBird_SaveSettings(void) {

    highScore = settings.highScore;
}


void FlappyBird_LoadSettings(void) {

    settings.volume = 50;
    settings.language = ENGLISH;
    settings.highScore = highScore;
} 