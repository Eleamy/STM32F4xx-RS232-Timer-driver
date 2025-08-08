#include "interrupts.h"
#include "nvic.h"
#include "usart.h"
#include "timer.h"

extern void (*callback_ptr)(void);

void TIM1_UP_TIM10_IRQHandler(void)
{

    TIM1->SR &= ~(1 << TIM_SR_UIF); // Clear the update interrupt flag

    callback_ptr(); // Call the callback function
}

void TIM2_IRQHandler(void)
{

    TIM2->SR &= ~(1 << TIM_SR_UIF); // Clear the update interrupt flag

    callback_ptr(); // Call the callback function
}

void TIM3_IRQHandler(void)
{
    
    callback_ptr(); // Call the callback function
    TIM3->SR &= ~(1 << TIM_SR_UIF); // Clear the update interrupt flag

}