// Lab9HMain.cpp
// Runs on MSPM0G3507
// Lab 9 ECE319H
// Flappy Bird Implementation
// Last Modified: 1/16/2024

#include <stdio.h>
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "../inc/ST7735.h"
#include "../inc/Clock.h"
#include "../inc/LaunchPad.h"
#include "../inc/TExaS.h"
#include "../inc/Timer.h"
#include "../inc/SlidePot.h"
#include "../inc/DAC5.h"
#include "SmallFont.h"
#include "LED.h"
#include "Switch.h"
#include "Sound.h"
#include "images/images.h"
#include "FlappyBird.h"

extern "C" void __disable_irq(void);
extern "C" void __enable_irq(void);
extern "C" void TIMG12_IRQHandler(void);

// ****note to ECE319K students****
// the data sheet says the ADC does not work when clock is 80 MHz
// however, the ADC seems to work on my boards at 80 MHz
// I suggest you try 80MHz, but if it doesn't work, switch to 40MHz
void PLL_Init(void){ // set phase lock loop (PLL)
  // Clock_Init40MHz(); // run this line for 40MHz
  Clock_Init80MHz(0);   // run this line for 80MHz
}

uint32_t M=1;
uint32_t Random32(void){
  M = 1664525*M+1013904223;
  return M;
}
uint32_t Random(uint32_t n){
  return (Random32()>>16)%n;
}

SlidePot Sensor(1663,97); // copy calibration from Lab 7

// Game engine runs at 30Hz
void TIMG12_IRQHandler(void){
  if((TIMG12->CPU_INT.IIDX) == 1){ // this will acknowledge
    // Sample slide pot for volume control
    uint32_t potValue = Sensor.In();
    
    // Read input switches
    uint32_t switchState = Switch_In();
    
    // Update game state based on switch inputs
    FlappyBird_HandleInput(switchState);
    
    // Update game state
    FlappyBird_Update();
  }
}

uint8_t TExaS_LaunchPadLogicPB27PB26(void){
  return (0x80|((GPIOB->DOUT31_0>>26)&0x03));
}

// Main function for Flappy Bird game
int main(void){
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  ST7735_InitPrintf();
  ST7735_FillScreen(ST7735_LIGHTGREY);
  
  // Set display rotation to landscape mode and flip upside down
  ST7735_SetRotation(3); // Rotate 270 degrees clockwise (flipped landscape)
  
  // Initialize game components
  Sensor.Init(); // PB18 = ADC1 channel 5, slidepot
  Switch_Init(); // initialize switches
  LED_Init();    // initialize LED
  Sound_Init();  // initialize sound
  DAC5_Init();
  // Initialize TExaS for debugging
  TExaS_Init(0,0,&TExaS_LaunchPadLogicPB27PB26); // PB27 and PB26
  
  // Initialize Timer G12 for periodic interrupts at 15Hz (slower refresh rate)
  TimerG12_IntArm(5333333,2);
  
  // Initialize the Flappy Bird game
  FlappyBird_Init();
  
  __enable_irq();
  
  // Run the Flappy Bird game
  FlappyBird_Run();
  
  // This should never be reached
  while(1){
  }
}
