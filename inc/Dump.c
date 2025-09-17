// Dump.c
// Your solution to ECE319K Lab 3 Spring 2025
// Author: Pranav Krishnan pk23377
// Last Modified: 2/10/25


#include <complex.h>
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "../inc/Timer.h"
#define MAXBUF 50
uint32_t DataBuffer[MAXBUF];
uint32_t TimeBuffer[MAXBUF];
uint32_t DebugCnt; // 0 to MAXBUF (0 is empty, MAXBUF is full)

// *****Debug_Init******
// Initializes your index or pointer.
// Input: none
// Output:none
void Debug_Init(void){
// students write this for Lab 3
// This function should also initialize Timer G12, call TimerG12_Init.
 // 0 to MAXBUF (0 is empty, MAXBUF is full)
 TimerG12_Init();
  DebugCnt = 0;

}

// *****Debug_Dump******
// Records one data and one time into the two arrays.
// Input: data is value to store in DataBuffer
// Output: 1 for success, 0 for failure (buffers full)
uint32_t Debug_Dump(uint32_t data){
// students write this for Lab 3
// The software simply reads TIMG12->COUNTERREGS.CTR to get the current time in bus cycles.

if(DebugCnt >= MAXBUF){
  return 0;
}
DataBuffer[DebugCnt] = data;
TimeBuffer[DebugCnt] = TIMG12->COUNTERREGS.CTR;

DebugCnt += 1;


  return 1; // success
}
// *****Debug_Dump2******
// Always record data and time on the first call to Debug_Dump2
// However, after the first call
//    Records one data and one time into the two arrays, only if the data is different from the previous call.
//    Do not record data or time if the data is the same as the data from the previous call
// Input: data is value to store in DataBuffer
// Output: 1 for success (saved or skipped), 0 for failure (buffers full)
uint32_t Debug_Dump2(uint32_t data){
// students write this for Lab 3
// The software simply reads TIMG12->COUNTERREGS.CTR to get the current time in bus cycles.
    if (DebugCnt >= MAXBUF) return 0;

    if (DebugCnt == 0 || DataBuffer[DebugCnt - 1] != data) { 
        DataBuffer[DebugCnt] = data;
        TimeBuffer[DebugCnt] = TIMG12->COUNTERREGS.CTR;
        DebugCnt++;
    }
    return 1;
}

// *****Debug_Period******
// Calculate period of the recorded data using mask
// Input: mask specifies which bit(s) to observe
// Output: period in bus cycles
// Period is defined as rising edge (low to high) to the next rising edge.
// Return 0 if there is not enough collected data to calculate period .
#define TIMER_FREQUENCY 100000000 // Example: 100 MHz, change based on actual timer

uint32_t Debug_Period(uint32_t mask) {
   if (DebugCnt < 2) return 0; 

   uint32_t last_high = 0;
   uint32_t total_sum = 0;
   uint32_t count = 0;
   uint32_t prev_d = 0;
   uint8_t first_rising_edge_found = 0; 

   for (int i = 0; i < DebugCnt; i++) {
       uint32_t curr_d = (DataBuffer[i] & mask) ? 1 : 0;

       if (prev_d == 0 && curr_d == 1) { // Rising edge detected
           if (first_rising_edge_found) { 
               uint32_t period;

               
               if (TimeBuffer[i] > last_high) {  
                   period = last_high - TimeBuffer[i];  
               } else {  
                   period = last_high + (0xFFFFFFFF - TimeBuffer[i]);  
               }

               total_sum += period;
               count++;
           } else {
               first_rising_edge_found = 1; 
           }
           last_high = TimeBuffer[i]; 
       }
       prev_d = curr_d;
   }

   if (count == 0) return 0; 

   return total_sum / count;
}




// *****Debug_Duty******
// Calculate duty cycle of the recorded data using mask
// Input: mask specifies which bit(s) to observe
// Output: period in percent (0 to 100)
// Period is defined as rising edge (low to high) to the next rising edge.
// High is defined as rising edge (low to high) to the next falling edge.
// Duty cycle is (100*High)/Period
// Return 0 if there is not enough collected data to calculate duty cycle.
uint32_t Debug_Duty(uint32_t mask){
    if (DebugCnt < 2) return 0;
    
    uint32_t last_rise = 0;
    uint32_t last_fall = 0;
    uint32_t pulse_width = 0;
    uint32_t total_sum = 0;
    uint32_t count = 0;
    uint32_t prev_d = 0;

    // students write this for Lab 3
    // This function should not alter the recorded data.
    // AND each recorded data with mask,
    //    if nonzero the signal is considered high.
    //    if zero, the signal is considered low.
    for (int i = 0; i < DebugCnt; i++) { 
        uint32_t curr_d = (DataBuffer[i] & mask) ? 1 : 0;

        if (prev_d == 0 && curr_d == 1) { // rising high
            if (last_rise != 0) { 
                uint32_t period;

                if (TimeBuffer[i] > last_rise) { 
                    period = (0xFFFFFFFF - TimeBuffer[i]) + last_rise;
                } else { 
                    period = last_rise - TimeBuffer[i]; 
                }

                total_sum += period;
                
            }
            last_rise = TimeBuffer[i]; // setting the last time the data was rising edge, regardless of if previous was or wasnt
        }

        if (prev_d == 1 && curr_d == 0) { // falling edge
            last_fall = TimeBuffer[i];

            uint32_t high_time;

            if (last_fall > last_rise) {
                high_time = (0xFFFFFFFF - last_fall) + last_rise;
            } else {
                high_time = last_rise - last_fall;
            }

            pulse_width += high_time; 
            count++;
        }

        prev_d = curr_d;
    }

    if (count == 0) { 
        return 0;
    }

    uint32_t avg_period = total_sum / count;
    uint32_t avg_pulse_width = pulse_width / count;  
    uint32_t duty = (100 * avg_pulse_width) / avg_period;

    return duty;
}

// Lab2 specific debugging code
uint32_t Theperiod;
uint32_t Theduty;
void Dump(void){
  uint32_t out = GPIOB->DOUT31_0&0x0070000; // PB18-PB16 outputs
  uint32_t in = GPIOB->DIN31_0&0x0F;        // PB3-PB0 inputs
  uint32_t data = out|in;                   // PB18-PB16, PB3-PB0
  uint32_t result = Debug_Dump(data);       // calls your Lab3 function
  if(result == 0){ // 0 means full
    Theperiod = Debug_Period(1<<18);        // calls your Lab3 function
    Theduty = Debug_Duty(1<<18);
   __asm volatile("bkpt; \n"); // breakpoint here
// observe Theperiod
  }
}