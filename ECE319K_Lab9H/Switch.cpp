/*
 * Switch.cpp
 *
 *  Created on: Nov 5, 2023
 *      Author:
 */
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
// LaunchPad.h defines all the indices into the PINCM table
void Switch_Init(void){
    // Initialize PB12, PB16, PB17, and PB18 as inputs with no pull-up
    IOMUX->SECCFG.PINCM[PB12INDEX] = 0x00040081; // input, no pull
    IOMUX->SECCFG.PINCM[PB16INDEX] = 0x00040081; // input, no pull
    IOMUX->SECCFG.PINCM[PB17INDEX] = 0x00040081; // input, no pull
    IOMUX->SECCFG.PINCM[PB18INDEX] = 0x00040081; // input, no pull
}
// return current state of switches
uint32_t Switch_In(void){
    // Read the GPIOB input data register
    uint32_t data = GPIOB->DIN31_0;
    
    // Extract the bits for PB12, PB16, PB17, and PB18
    // PB12 is bit 12, PB16 is bit 16, PB17 is bit 17, PB18 is bit 18
    uint32_t result = 0;
    if (data & (1 << 12)) result |= 0x01; // PB12 for bird movement
    if (data & (1 << 16)) result |= 0x02; // PB16 for pause
    if (data & (1 << 17)) result |= 0x04; // PB17 for start
    if (data & (1 << 18)) result |= 0x08; // PB18 for volume (slide pot)
    
    return result;
}
