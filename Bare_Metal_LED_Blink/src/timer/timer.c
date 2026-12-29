#include "timer.h"

#include <stddef.h>

#define TIM2_BASE 0x40000000
#define TIM2_CR1 *((volatile uint32_t*)(TIM2_BASE))
#define TIM2_CNT *((volatile uint32_t*)(TIM2_BASE + 0x24))
#define TIM2_PSC *((volatile uint32_t*)(TIM2_BASE + 0x28))
#define TIM2_ARR *((volatile uint32_t*)(TIM2_BASE + 0x2C))
#define TIM2_DIER (*(volatile uint32_t*)(TIM2_BASE + 0x0C))
#define TIM2_DIER_UIE 1
#define TIM2_SR (*(volatile uint32_t*)(TIM2_BASE + 0x10))
#define TIM2_SR_UIF 1

#define TIM2_FREQ 8000000

#define NVIC_ISER0 (*(volatile uint32_t*)0xE000E100)

#define RCC_BASE 0x40021000
#define RCC_APB1ENR (*(volatile uint32_t*)(RCC_BASE + 0x1C))
#define RCC_APB1ENR_TIM2EN 1

irq_handler_t tim2_irq_handler_ptr = NULL;

void tim2_irq_handler(void) {
  if (tim2_irq_handler_ptr != NULL) {
    tim2_irq_handler_ptr();
    TIM2_SR &= ~TIM2_SR_UIF;
  }
}

void set_timer_freq_hz(uint32_t freq_hz) {
  // Turn APB1 on
  RCC_APB1ENR |= RCC_APB1ENR_TIM2EN;

  // Enable TIM2 update interrupt
  TIM2_DIER |= TIM2_DIER_UIE;

  // Enable IRQ 28 in NVIC
  NVIC_ISER0 |= (1 << TIM2_IRQn);

  // Set prescaler (72MHz / (7199 + 1) = 10 kHz)
  TIM2_PSC = 7199;

  // Set current counter value
  TIM2_CNT = 0;

  // Set counter overflow value (10 kHz / freq_hz)
  TIM2_ARR = 10000 / freq_hz - 1;

  // Enable clock
  TIM2_CR1 = 1;
}

void set_irq_handler(irq_handler_t irq_handler) {
  tim2_irq_handler_ptr = irq_handler;
}
