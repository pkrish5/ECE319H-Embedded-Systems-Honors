/* ECE319K_Lab4main.c
 * Traffic light FSM
 * ECE319H students must use pointers for next state
 * ECE319K students can use indices or pointers for next state
 * Pranav Krishnan Keshav Bharghava
  */

//#include <cstdint>
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
#include "../inc/Clock.h"
#include "../inc/UART.h"
#include "../inc/Timer.h"
#include "../inc/Dump.h"  // student's Lab 3
#include <stdio.h>
#include <string.h>
// put both EIDs in the next two lines
const char EID1[] = "pk23377"; //  ;replace abc123 with your EID
const char EID2[] = "kb45696"; //  ;replace abc123 with your EID
// Hint implement Traffic_Out before creating the struct, make struct match your Traffic_Out
#define goS 0
#define waitS 1
#define offSouth 2
#define goWalk 3
#define rWalk1 4
#define oWalk1 5
#define rWalk2 6
#define oWalk2 7
#define offWalk 8
#define goWest 9
#define waitW 10
#define offWest 11
#define goTime 200
#define waitTime 50
#define offTime 50
#define flashTime 25


typedef struct state{
  uint32_t output;
  uint8_t wait;
  uint8_t next[8];
}state;

state FSM[12] = {{0x00010402,goTime,{goS, waitS,waitS,waitS,goS,waitS,waitS,waitS}},
{0x01020402,waitTime,{offSouth,offSouth,offSouth,offSouth,offSouth,offSouth,offSouth,offSouth}},
{0x02040402,offTime,{offSouth,goWalk,goWest,goWalk,goS,goWalk,goWest,goWalk}},
{0x03040407,goTime,{goWalk,goWalk,rWalk1,rWalk1,rWalk1,rWalk1,rWalk1,rWalk1}},
{0x04040402,flashTime,{oWalk1,oWalk1,oWalk1,oWalk1,oWalk1,oWalk1,oWalk1,oWalk1}},
{0x05040400,flashTime,{rWalk2,rWalk2,rWalk2, rWalk2,rWalk2,rWalk2, rWalk2,rWalk2}},
{0x06040402,flashTime,{oWalk2, oWalk2, oWalk2, oWalk2, oWalk2, oWalk2, oWalk2, oWalk2}},
{0x07040400,flashTime,{offWalk,offWalk,offWalk,offWalk,offWalk,offWalk,offWalk,offWalk}},
{0x08040402,offTime,{offWalk,goWalk,goWest,goWest,goS,goS,goS,goWest}},
{0x09040102,goTime,{goWest,waitW,goWest,waitW,waitW,waitW,waitW,waitW}},
{0x0A040202,waitTime,{offWest,offWest,offWest,offWest,offWest,offWest,offWest,offWest}},
{0x0B040402,offTime,{offWest,goWalk,goWest,goWalk,goS, goS, goS, goS}}};
// initialize all 6 LED outputs and 3 switch inputs
// assumes LaunchPad_Init resets and powers A and B
void Traffic_Init(void){ // assumes LaunchPad_Init resets and powers A and B
 // Output
IOMUX->SECCFG.PINCM[PB0INDEX] = 0x81;
GPIOB->DOE31_0 |= 0x01; // PB0 output;
IOMUX->SECCFG.PINCM[PB1INDEX] = 0x81;
GPIOB->DOE31_0 |= 0x02; // PB1 output;
IOMUX->SECCFG.PINCM[PB2INDEX] = 0x81;
GPIOB->DOE31_0 |= 0x04; // PB2 output;
IOMUX->SECCFG.PINCM[PB8INDEX] = 0x81;
GPIOB->DOE31_0 |= 0x100; // PB8 output;
IOMUX->SECCFG.PINCM[PB7INDEX] = 0x81;
GPIOB->DOE31_0 |= 0x80; // PB7 output;
IOMUX->SECCFG.PINCM[PB6INDEX] = 0x81;
GPIOB->DOE31_0 |= 0x40; // PB6 output;

IOMUX->SECCFG.PINCM[PB22INDEX] = 0x81;
GPIOB->DOE31_0 |= (1<<22); // PB22 output;blue
IOMUX->SECCFG.PINCM[PB27INDEX] = 0x81;
GPIOB->DOE31_0 |= (1<<27); // PB27 output; green
IOMUX->SECCFG.PINCM[PB26INDEX] = 0x81;
GPIOB->DOE31_0 |= (1<<26); // PB26 output;red
//inputs
IOMUX->SECCFG.PINCM[PB15INDEX] = 0x00040081;
IOMUX->SECCFG.PINCM[PB16INDEX] = 0x00040081;
IOMUX->SECCFG.PINCM[PB17INDEX] = 0x00040081;






}
void delay(int count) {
    count -= 2; // Equivalent to "SUBS R0, R0, #2"

    while (count >= 0) { // Equivalent to "BHS dloop"
        count -= 4; // Equivalent to "SUBS R0, R0, #4"
        __asm__("nop"); // NOP (No Operation) for timing accuracy
    }
}
/* Activate LEDs
* Inputs: west is 3-bit value to three east/west LEDs
*         south is 3-bit value to three north/south LEDs
*         walk is 3-bit value to 3-color positive logic LED on PB22,PB26,PB27
* Output: none
* - west =1 sets west green
* - west =2 sets west yellow
* - west =4 sets west red
* - south =1 sets south green
* - south =2 sets south yellow
* - south =4 sets south red
* - walk=0 to turn off LED
* - walk bit 22 sets blue color
* - walk bit 26 sets red color
* - walk bit 27 sets green color
* Feel free to change this. But, if you change the way it works, change the test programs too
* Be friendly*/
void Traffic_Out(uint32_t south, uint32_t west, uint32_t walk){
  GPIOB->DOUTCLR31_0 = (1<<8) | (1<<7) | (1<<6) | (1<<2) | (1<<1) | (1<<0);
  switch (west) {
    case 0x01://Green
    GPIOB->DOUTSET31_0 = (1<<6);
    break;
    case 0x02://Yellow

    GPIOB->DOUTSET31_0 = (1<<7);
    break;
    case 0x04://Red

    GPIOB->DOUTSET31_0 = (1<<8);
    break;
    
    default:
    GPIOB->DOUTCLR31_0 = (1<<8);
    GPIOB->DOUTCLR31_0 = (1<<7);
    GPIOB->DOUTCLR31_0 = (1<<6);
    break;
  }
  switch (south) {
    case 0x01:// Green
    GPIOB->DOUTSET31_0 = (1<<0);
    break;
    case 0x02:// Yellow
    GPIOB->DOUTSET31_0 = (1<<1);
    break;
    case 0x04:// Red
    GPIOB->DOUTSET31_0 = (1<<2);
    
    break;
    
    default:// all off
    GPIOB->DOUTCLR31_0 = (1<<0);
    GPIOB->DOUTCLR31_0 = (1<<1);
    GPIOB->DOUTCLR31_0 = (1<<2);
    break;
  }

   switch (walk) {
    case 0x07:// white
    GPIOB->DOUTSET31_0 = (1<<26);
    GPIOB->DOUTSET31_0 = (1<<27);
    GPIOB->DOUTSET31_0 = (1<<22);
   
    break;
    case 0x02:// red
    GPIOB->DOUTCLR31_0 = (1<<22);
    GPIOB->DOUTCLR31_0 = (1<<27);
    GPIOB->DOUTSET31_0 = (1<<26);
    break;
    case 0x04:// Blue
    GPIOB->DOUTCLR31_0 = (1<<22);
    GPIOB->DOUTCLR31_0 = (1<<26);
    GPIOB->DOUTSET31_0 = (1<<27);
    break;
    
    default:// all off
    GPIOB->DOUTCLR31_0 = (1<<22);
    GPIOB->DOUTCLR31_0 = (1<<26);
    GPIOB->DOUTCLR31_0 = (1<<27);
    break;
  }
}

/* Read sensors
 * Input: none
 * Output: sensor values
 * - bit 0 is west car sensor
 * - bit 1 is south car sensor
 * - bit 2 is walk people sensor
* Feel free to change this. But, if you change the way it works, change the test programs too
 */
uint32_t Traffic_In(void){
  uint32_t Output = 0;
  if((GPIOB->DIN31_0&(1<<17)) != 0){
    Output |= 0x01;
  } 
  if((GPIOB->DIN31_0&(1<<15)) != 0){
    Output |= 0x02;
  } 
  if((GPIOB->DIN31_0&(1<<16)) != 0){
    Output |= 0x04;
  } 
    return Output;
}


// use main1 to determine Lab4 assignment
void Lab4Grader(int mode);
void Grader_Init(void);
int main1(void){ // main1
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Lab4Grader(1); // print assignment, no grading
  while(1){
  }
}
// use main2 to debug LED outputs
// at this point in ECE319K you need to be writing your own test functions
// modify this program so it tests your Traffic_Out  function
int main2(void){ // main2
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Grader_Init(); // execute this line before your code
  LaunchPad_LED1off();
  Traffic_Init(); // your Lab 4 initialization
  if((GPIOB->DOE31_0 & 0x20)==0){
    UART_OutString("access to GPIOB->DOE31_0 should be friendly.\n\r");
  }
  UART_Init();
  UART_OutString("Lab 4, Spring 2025, Step 1. Debug LEDs\n\r");
  UART_OutString("EID1= "); UART_OutString((char*)EID1); UART_OutString("\n\r");
  UART_OutString("EID2= "); UART_OutString((char*)EID2); UART_OutString("\n\r");
  while(1){
    // write code to test your Traffic_Out
    int n = 10;
    Traffic_Out( 1,  1, (1<<22|1<<27|1<<26));
    Clock_Delay(800000*n);
    Traffic_Out( 2,  2,  (1<<26));
    Clock_Delay(800000*n);
    Traffic_Out( 4,  4,  (1<<22|1<<27|1<<26));
    Clock_Delay(800000*n);
    Traffic_Out( 0,  0,  (0));

    if((GPIOB->DOUT31_0&0x20) == 0){
      UART_OutString("DOUT not friendly\n\r");
    }
  }
}
// use main3 to debug the three input switches
// at this point in ECE319K you need to be writing your own test functions
// modify this program so it tests your Traffic_In  function
int main3(void){ // main3
  uint32_t last=0,now;
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Traffic_Init(); // your Lab 4 initialization
  Debug_Init();   // Lab 3 debugging
  UART_Init();
  __enable_irq(); // UART uses interrupts
  UART_OutString("Lab 4, Spring 2025, Step 2. Debug switches\n\r");
  UART_OutString("EID1= "); UART_OutString((char*)EID1); UART_OutString("\n\r");
  UART_OutString("EID2= "); UART_OutString((char*)EID2); UART_OutString("\n\r");
  while(1){
    now = Traffic_In(); // Your Lab4 input
    if(now != last){ // change
      UART_OutString("Switch= 0x"); UART_OutUHex(now); UART_OutString("\n\r");
      Debug_Dump(now);
    }
    last = now;
    Clock_Delay(800000); // 10ms, to debounce switch
  }
}
// use main4 to debug using your dump
// proving your machine cycles through all states
int main4(void){// main4
uint32_t input;
  Clock_Init80MHz(0);
  LaunchPad_Init();
  LaunchPad_LED1off();
  Traffic_Init(); // your Lab 4 initialization
 // set initial state
  Debug_Init();   // Lab 3 debugging
  UART_Init();
  __enable_irq(); // UART uses interrupts
  UART_OutString("Lab 4, Spring 2025, Step 3. Debug FSM cycle\n\r");
  UART_OutString("EID1= "); UART_OutString((char*)EID1); UART_OutString("\n\r");
  UART_OutString("EID2= "); UART_OutString((char*)EID2); UART_OutString("\n\r");
// initialize your FSM
  SysTick_Init();   // Initialize SysTick for software waits
   uint32_t westdata = 0;
  uint32_t southdata = 0;
  uint32_t walkdata = 0;
  uint32_t inputdata = 0;
  uint32_t nextstate = 0;
  uint32_t output = 0;
  state *structptr = NULL;
  uint32_t waittime = 0;
  uint8_t *nextarrptr = NULL;

  while(1){

      // 1) output depending on state using Traffic_Out
      // call your Debug_Dump logging your state number and output
      // 2) wait depending on state
      // 3) input from switches
      // 4) next depends on state and input
      structptr = FSM + nextstate;
      output = structptr->output;
      southdata = (output&0x00FF0000);
      southdata = (southdata>>16);
      westdata = (output&0x0000FF00);
      westdata =(westdata>>8);
      walkdata = (output&0x000000FF);
      Traffic_Out(southdata , westdata, walkdata);
      //Debug_Dump(nextstate); 
      //Debug_Dump(output); 
      waittime = structptr->wait;
      Clock_Delay(800000*waittime);
      inputdata = 0x07; // Your Lab4 input
      nextarrptr = (structptr->next);
      nextstate = *(nextarrptr+inputdata);
  }
}
// use main5 to grade
int main(void){// main5
  Clock_Init80MHz(0);
  LaunchPad_Init();
  Grader_Init(); // execute this line before your code
  LaunchPad_LED1off();
  Traffic_Init(); // your Lab 4 initialization
// initialize your FSM
  SysTick_Init();   // Initialize SysTick for software waits
  // initialize your FSM
  Lab4Grader(1); // activate UART, grader and interrupts
  uint32_t westdata = 0;
  uint32_t southdata = 0;
  uint32_t walkdata = 0;
  uint32_t inputdata = 0;
  uint32_t nextstate = 0;
  uint32_t output = 0;
  state *structptr = NULL;
  uint32_t waittime = 0;
  uint8_t *nextarrptr = NULL;

  while(1){

      // 1) output depending on state using Traffic_Out
      // call your Debug_Dump logging your state number and output
      // 2) wait depending on state
      // 3) input from switches
      // 4) next depends on state and input
      structptr = FSM + nextstate;
      output = structptr->output;
      southdata = (output&0x00FF0000);
      southdata = (southdata>>16);
      westdata = (output&0x0000FF00);
      westdata =(westdata>>8);
      walkdata = (output&0x000000FF);
      Traffic_Out(southdata , westdata, walkdata);
      Debug_Dump(nextstate); 
      Debug_Dump(output); 
      waittime = structptr->wait;
      Clock_Delay(800000*waittime);
      inputdata = Traffic_In(); // Your Lab4 input
      nextarrptr = (structptr->next);
      nextstate = *(nextarrptr+inputdata);
  }
}

