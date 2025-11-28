
#include <stdint.h>
#include <stdio.h>
#include "stm32f446xx.h"
#include "interrupt.h"

extern volatile uint32_t ticks;



// Interrupt Handler for SysTick Interrupt
/*
void SysTick_Handler(void){
	ticks++;
}
*/

void TIM2_IRQHandler(void){
    if (TIM2->SR & TIM_SR_UIF)
    {
        // Effacer le flag d'interruption
        TIM2->SR &= ~TIM_SR_UIF;
        // Incrémenter le compteur de ticks
        ticks++;
    }
}

//////////////// HOW TO SETUP INTERUPT ? ///////////
// 1. Activate the NVIC IT :  NVIC_EnableIRQ().
// 2. Define the Event that generate IT : GPIO Rising Edge, Timer Update, USART RX not empty...
// 3. Write the corresponding ISR (Interrupt Sub-Routine) code. Do not forget to reset IT Flag.

///////////////         EXTI             //////////
// When using EXTI, to define the Event that generate IT (2), we need :
// a. Enable SYSCFG peripheral clock.
// b. Select the right PORT connected to EXTIx : SYSCFR->EXTICR.
// c. Unmask IT on EXTIx : EXTI->IMR.
// d. Select Rising or falling trigger edge :  EXTI->RTSR or EXTI->FTSR.

