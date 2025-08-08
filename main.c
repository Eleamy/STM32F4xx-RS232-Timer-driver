#include "gpio.h"
#include "nvic.h"
#include "terminal.h"
#include "timer.h"

void callback_function(void)
{
    terminal_println("Timer callback function called\r");
}
void software_delay(uint32 delay)
{
    volatile uint32 i;
    for (i = 0; i < delay; i++)
    {
        __asm("nop"); // 'nop' assembly instruction, takes 1 clock cycle
    }
}
void (*callback_ptr)(void) = callback_function;


uint32 main(void)
{


    gpio_setup_pin(GPIOA, pin_9, high_speed, alternate_function, push_pull, no_pull); // set as alternate function for USART
    gpio_setup_pin(GPIOA, pin_10, high_speed, alternate_function, push_pull, no_pull);
    // gpio_setup_pin(GPIOA, pin_1, input, push_pull, low_speed, no_pull); // button pin
    gpio_setup_AF(GPIOA, pin_9, AF7);                                   // UART protocol (RS232)
    gpio_setup_AF(GPIOA, pin_10, AF7);                                  // UART protocol (RS232)

    terminal_init();
    terminal_println("Timer Test \r");

    TimerInitStruct initStruct;
    initStruct.frequency = 1000;         // 1 kHz
    initStruct.direction = tim_up_count; // Count down
    initStruct.auto_reload_value = 1000; // 1 second
    initStruct.repetitions = 0;          // No repetitions
    initStruct.channel = tim_channel_1;  // Use channel 1 for output

    timer_init(TIM3, &initStruct);
    timer_enable_interrupt(TIM3); // Enable timer interrupt
    timer_start(TIM3);
    
    while (1)
    {
    }
    
    return 0;
}
