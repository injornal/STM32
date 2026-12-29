#ifndef TIMER_H_
#define TIMER_H_

#include <stdint.h>

#define TIM2_IRQn 28

typedef void (*irq_handler_t)(void);

void tim2_irq_handler(void);

void set_timer_freq_hz(uint32_t freq_hz);
void set_irq_handler(irq_handler_t irq_handler);

#endif  // TIMER_H_
