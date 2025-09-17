//****************** Toggle.s ***************
// Program initially written by: Yerraballi and Valvano
// Author: Jonathan Valvano
// Last Modified: 1/16/2023
// Brief description of the program: Toggle LED
// Hardware connections:
//  PA0 is red LED1,   index 0 in IOMUX PINCM table
// PB22 is BLUE LED2,  index 49 in IOMUX PINCM table
// PB26 is RED LED2,   index 56 in IOMUX PINCM table
// PB27 is GREEN LED2, index 57 in IOMUX PINCM table
// PA18 is S2 positive logic switch,  index 39 in IOMUX PINCM table
// PB21 is S3 negative logic switch,  index 48 in IOMUX PINCM table
       .data
       .align 2
// Declare global variables here if needed
// with the .space assembly directive

// I/O port addresses
    .include "../inc/msp.s"

// Instructions go in FLASH ROM
       .text
       .thumb
       .align 2
       .global main
       .global LaunchPad_Init

   
main: MOVS R0,#0
      BL   LaunchPad_Init
      BL   LED_Init // PB1 output
// R4 is H, the time the LED is on
      LDR  R4,=600000
// R5 is L, the time the LED is off
      LDR  R5,=200000
PWM:  BL   LED_On  // PB1=1
      MOVS R0,R4   // H
      BL   Delay
      BL   LED_Off // PB1=0
      MOVS R0,R5   // L
      BL   Delay
      B    PWM
// PA0 is output
LED_Init: // PB1 output
  LDR  R1,=0x00000081
  LDR  R0,=IOMUXPB1
  STR  R1,[R0] // PB1 is out
  LDR  R0,=GPIOB_DOE31_0
  LDR  R1,[R0]
  MOVS R2,#0x02 // PB1
  ORRS R1,R1,R2
  STR  R1,[R0]  // enable out
  BX   LR
LED_OffSlow:
  MOVS R2,#0x02 // mask for bit 1
  LDR  R1,=GPIOB_DOUT31_0
  LDR  R0,[R1]
  BICS R0,R0,R2 // clear bit 1
  STR  R0,[R1]  // PB1=0
  BX   LR
LED_Off:
  MOVS R2,#0x02 // mask for bit 1
  LDR  R1,=GPIOB_DOUTCLR31_0
  STR  R2,[R1]  // PB1=0
  BX   LR
LED_OnSlow:
  MOVS R2,#0x02 // mask for bit 1
  LDR  R1,=GPIOB_DOUT31_0
  LDR  R0,[R1]
  ORRS R0,R0,R2 // set bit 1
  STR  R0,[R1]  // PB1=1
  BX   LR
LED_On:
  MOVS R2,#0x02 // mask for bit 1
  LDR  R1,=GPIOB_DOUTSET31_0
  STR  R2,[R1]  // PB1=1
  BX   LR
Init:
   PUSH {LR}
   BL   LaunchPad_Init
  LDR  R1,=0x00000081
  LDR  R0,=IOMUXPB1
  STR  R1,[R0] // PB1 is out
  LDR  R0,=GPIOB_DOE31_0
  LDR  R1,[R0]
  MOVS R2,#0x02 // PB1
  ORRS R1,R1,R2
  STR  R1,[R0]  // enable out
   POP  {PC}


// delay
// input: R0 bus cycles
// output: none
Delay:
   SUBS R0,R0,#2
dloop:
   SUBS R0,R0,#4 // C=1 if no overflow
   NOP           // C=0 on pass through 0
   BHS  dloop
   BX   LR

    .end          // end of file
