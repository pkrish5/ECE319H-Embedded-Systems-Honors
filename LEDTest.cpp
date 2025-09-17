#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
#include "../inc/Clock.h"

int main(void) {
    // Initialize the LaunchPad
    LaunchPad_Init();
    
    // Turn on all three LEDs
    // Green LED (PA26)
    GPIOA->DOUTSET31_0 = (1<<26);
    // Yellow LED (PA27)
    GPIOA->DOUTSET31_0 = (1<<27);
    // Red LED (PA24)
    GPIOA->DOUTSET31_0 = (1<<24);
    
    while(1) {
        // Keep the LEDs on
    }
} 