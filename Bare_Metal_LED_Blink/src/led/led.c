#include "led.h"

#include <stdlib.h>

#include "timer.h"

// register address
#define RCC_BASE 0x40021000
#define GPIOC_BASE 0x40011000
#define RCC_APB2ENR *(volatile uint32_t*)(RCC_BASE + 0x18)
#define GPIOC_CRH *(volatile uint32_t*)(GPIOC_BASE + 0x04)
#define GPIOC_ODR *(volatile uint32_t*)(GPIOC_BASE + 0x0C)

// bit fields
#define RCC_IOPCEN (1 << 4)
#define GPIOC13 (1UL << 13)

#define BLINK_SLOW 1  // Hz
#define BLINK_FAST 5  // Hz

extern volatile uint32_t systick_counter;

void error(void);
int enable_standby_led(void);
static void init_clock(void);
static void turn_on_led(void);
static void turn_off_led(void);
static void toggle_led(void);
static void blink_led(uint32_t wait_ms);

int enable_standby_led(void) {
  init_clock();
  set_timer_freq_hz(BLINK_SLOW);
  set_irq_handler(toggle_led);
  return EXIT_SUCCESS;
}

__attribute__((noreturn)) void error_led_blink(void) {
  init_clock();
  while (1) {
    blink_led(BLINK_FAST);
  }
}

static void init_clock(void) {
  RCC_APB2ENR |= RCC_IOPCEN;
  GPIOC_CRH &= 0xFF0FFFFF;
  GPIOC_CRH |= 0x00200000;
}

static void turn_on_led(void) { GPIOC_ODR &= ~GPIOC13; }

static void turn_off_led(void) { GPIOC_ODR |= GPIOC13; }

static void toggle_led(void) { GPIOC_ODR ^= GPIOC13; }

static void blink_led(uint32_t wait_ms) {
  turn_on_led();
  for (volatile uint32_t i = 0; i < 8000u * wait_ms; ++i) {
  }
  turn_off_led();
  for (volatile uint32_t i = 0; i < 8000u * wait_ms; ++i) {
  }
}
