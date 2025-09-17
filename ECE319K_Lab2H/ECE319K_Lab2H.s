//****************** ECE319K_Lab2H.s ***************
// Your solution to Lab 2 in assembly code
// Author: Pranav Krishnan
// Last Modified: 1/30/25
// ECE319H Spring 2025 (ECE319K students do Lab2)

    .include "../inc/msp.s"

        .data
        .align 2
// Declare global variables here if needed
// with the .space assembly directive

        .text
        .thumb
        .align 2
Delay: SUBS R0,R0,#2
dloop: SUBS R0,R0,#4 // 4 cycles per loop
       NOP
       BHS  dloop
       BX   LR
        .align 2
        .global EID
EID:    .string "PK23377" // replace ZZZ123 with your EID here
        .align 2
  .equ dot,100
  .equ dash,(3*dot)
  .equ shortgap,(2*dot)  // because it will send an interelement too
  .equ interelement,dot
 

  Morse:
  .long  dot,  dash,    0,    0, 0 // A
  .long  dash,  dot,  dot,  dot, 0 // B
  .long  dash,  dot, dash,  dot, 0 // C
  .long  dash,  dot,  dot,    0, 0 // D
  .long  dot,     0,    0,    0, 0 // E
  .long  dot,   dot, dash,  dot, 0 // F
  .long  dash, dash,  dot,    0, 0 // G
  .long  dot,   dot,  dot,  dot, 0 // H
  .long  dot,   dot,    0,    0, 0 // I
  .long  dot,  dash, dash, dash, 0 // J
  .long  dash,  dot, dash,    0, 0 // K
  .long  dot,  dash,  dot,  dot, 0 // L
  .long  dash, dash,    0,    0, 0 // M
  .long  dash,  dot,    0,    0, 0 // N
  .long  dash, dash, dash,    0, 0 // O
  .long  dot,  dash, dash,  dot, 0 // P
  .long  dash, dash,  dot, dash, 0 // Q
  .long  dot,  dash,  dot,    0, 0 // R
  .long  dot,   dot,  dot,    0, 0 // S
  .long  dash,    0,    0,    0, 0 // T
  .long  dot,   dot, dash,    0, 0 // U
  .long  dot,   dot,  dot, dash, 0 // V
  .long  dot,  dash, dash,    0, 0 // W
  .long  dash,  dot,  dot, dash, 0 // X
  .long  dash,  dot, dash, dash, 0 // Y
  .long  dash, dash,  dot,  dot, 0 // Z

  .align 2
  .global Lab2Grader
  .global Lab2
  .global SendDot
  .global SendDash
  .global Debug_Init // Lab3 programs
  .global Dump       // Lab3 programs

// Switch input: PB2 PB1 or PB0, depending on EID
// LED output:   PB18 PB17 or PB16, depending on EID
// logic analyzer pins PB18 PB17 PB16 PB2 PB1 PB0
// analog scope pin PB20
Lab2:
// Initially the main program will
PUSH {R4-R7,LR}  // Save caller-saved registers
  
//   reset and power enable both Port A and Port B
// Lab2Grader will
//   configure interrupts  on TIMERG0 for grader or TIMERG7 for TExaS
//   initialize ADC0 PB20 for scope,

//   initialize UART0 for grader or TExaS
      // 0 for info, 1 debug with logic analyzer, 2 debug with scope, 10 for grade\
    BL   Lab2Init   // you initialize input pin and output pin
    BL Debug_Init 
    
     //BL   LED_On     // Turn LED on

     // wait 1 sec
         // L is dot,dash,dot,dot

 loop:
    //  BL ReadSwitch
    // CMP R0, #0        // If PB0 is not pressed, loop
    //  BEQ loop// Stay in loop until button is pressed

       MOVS R0, #0x4F      // Set R0 to 'O'

    // set_H:
      //MOVS R0, #0x48      // Set R0 to 'H'

         
     
     SUBS R0, #65
     LDR R5, =20
     MULS R0, R0, R5 
     LDR R1, =Morse
     ADDS R0, R0, R1
     MOVS R4, R0// R4 holds value adress of each dot or dash 
     LDR R2, [R4]
     LoopLed:
     PUSH{R2}
     BL LED_On
     BL Dump 
     POP{R2}
     LDR R5, =80000

     MULS R2, R2, R5
     MOVS R0, R2
     BL Delay
     PUSH{R2}
     BL LED_Off
     BL Dump 
     POP{R2}
     LDR R2, =100 // same as pop
     LDR R5, =80000
     MULS R2, R2, R5
     MOVS R0, R2
     BL Delay
     LDR R5, =4
     ADDS R4, R4, R5
     LDR  R2, [R4]
     MOVS R3, #0
     
     CMP R2, R3
     BNE LoopLed 

    b loop
    //   BL LED_On         // Turn LED on when PB0 is pressed
    //   LDR R0, =16000000
    //   BL Delay          // Wait a little to see it
    //   BL LED_Off        // Turn LED off
 
POP {R4-R7,PC}


// make switch an input, LED an output
// PortB is already reset and powered
// Set IOMUX for your input and output
// Set GPIOB_DOE31_0 for your output (be friendly)
Lab2Init:
PUSH {R4-R7,LR}
LDR  R1, =IOMUXPB0
LDR  R0, =0x00040081
STR R0, [R1]



// Set PA18 as output
LDR  R1, =0x00000081
LDR  R0, =IOMUXPB18
STR  R1, [R0]  // PA18 as GPIO output

LDR  R0, =GPIOB_DOE31_0
LDR  R1, [R0]
LDR R2, =0x40000  // PB18 bit mask (bit 18)
ORRS R1, R1, R2
STR  R1, [R0] // Enable PA18 as output
POP {R4-R7,PC}
 
// //OUTPUT PINCM
// LDR R0, =GPIOB_DOE31_0
// MOVS R1, #0x81 
// LDR R0, =IOMUXPB18 
// STR R1, [R0]
// //OUTPUT DOE
// LDR R0,=GPIOA_DOE31_0
// LDR R1, [R0]
// LDR R2, =0x40000
// ORRS R1, R1, R2
// STR R1, [R0]




  


//Delay logic from valvano textbook
//Delay for 1/2 second
//Input R0:Bus Cycles


LED_On:
  LDR R2, =0x40000 // mask for bit 1
  LDR  R1,=GPIOB_DOUTSET31_0
  STR  R2,[R1]  // PB1=1
  BX LR
LED_Off:
  LDR R2, =0x40000 // mask for bit 1
  LDR  R1,=GPIOB_DOUTCLR31_0
  STR  R2,[R1]  // PB1=0
  BX LR
ReadSwitch:
    LDR R1, =GPIOB_DIN31_0  
    LDR R0, [R1]            
    MOVS R2, #1      
    ANDS R0, R2 
 // OUTPUT IN R0
    BX LR

.end

// LedOn:
// LDR R0, =GPIOB_DOUT31_0
// LDR R1, [R0]
// MOVS R2, #0x02
// ORRS R1, R1, R2
// STR R1, [R0]
// BX LR


// LedOff:
// LDR R0, GPIOB-DOU31-O
// LDR R1, [R0]
// MOVS R2, #0x02
// BICS R1, R1, R2
// STR R1, [R0]
// BX LR


// gpioInput:
// //Outputs 0 if open and 1 if switch is closed
// LDR R1, =GPIOB-DIN31-0
// LDR R0, [R1]
// MOVS R2, #0x01
// ANDS R0, R0, R2
// BX LR



//From TEXTBOOK Volvono 2.6.1
