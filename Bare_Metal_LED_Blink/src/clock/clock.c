#include <stdint.h>

#define RCC_BASE 0x40021000
#define RCC_CR (*(volatile uint32_t*)(RCC_BASE + 0x00))
#define RCC_CFGR (*(volatile uint32_t*)(RCC_BASE + 0x04))
#define RCC_CR_HSEON (1u << 16)
#define RCC_CR_HSERDY (1u << 17)
#define RCC_CR_PLLON (1u << 24)
#define RCC_CR_PLLRDY (1u << 25)
#define RCC_CFGR_SW (0b11)
#define RCC_CFGR_SW_PLL (0b10)
#define RCC_CFGR_SWS (0b11 << 2)
#define RCC_CFGR_SWS_PLL (0b10 << 2)
#define RCC_CFGR_PLLSRC (1u << 16)
#define RCC_CFGR_PLLSRC_HSE (1u << 16)
#define RCC_CFGR_PLLXTPRE (1u << 17)
#define RCC_CFGR_PLLMULL (0b1111 << 18)
#define RCC_CFGR_PLLMULL9 (0b0111 << 18)
#define RCC_CFGR_HPRE (0b1111 << 4)
#define RCC_CFGR_HPRE_DIV1 (0b0000 << 4)
#define RCC_CFGR_PPRE1_DIV2 (0b100 << 8)
#define RCC_CFGR_PPRE2_DIV1 (0b000 << 11)
#define RCC_CFGR_PPRE2 (0b111 << 11)
#define FLASH_BASE 0x40022000
#define FLASH_ACR (*(volatile uint32_t*)(FLASH_BASE + 0x00))
#define FLASH_ACR_PRFTBE (1u << 4)
#define FLASH_ACR_LATENCY (0b111)
#define FLASH_ACR_LATENCY_2 (0b010)

void clock_init(void) {
  // 1. Enable HSE
  RCC_CR |= RCC_CR_HSEON;
  while (!(RCC_CR & RCC_CR_HSERDY));

  // 2. Configure Flash 2 wait states
  FLASH_ACR |= FLASH_ACR_PRFTBE;
  FLASH_ACR &= ~FLASH_ACR_LATENCY;
  FLASH_ACR |= FLASH_ACR_LATENCY_2;

  // 3. Setup bus prescalers
  // AHB = SYSCLK / 1 = 72 MHz
  RCC_CFGR |= RCC_CFGR_HPRE_DIV1;

  // APB1 = HCLK / 2 = 36 MHz (max allowed for APB1)
  RCC_CFGR |= RCC_CFGR_PPRE1_DIV2;

  // APB2 = HCLK / 1 = 72 MHz
  RCC_CFGR |= RCC_CFGR_PPRE2_DIV1;

  // 4. Configure PLL: HSE as input (bit 16), PLLMUL = 9 (bits 18:21 -> 0b0111)
  RCC_CFGR &=
      (uint32_t)(~(RCC_CFGR_PLLSRC | RCC_CFGR_PLLXTPRE | RCC_CFGR_PLLMULL));
  RCC_CFGR |= (RCC_CFGR_PLLSRC_HSE | RCC_CFGR_PLLMULL9);

  // 5. Enable PLL and wait for lock
  RCC_CR |= RCC_CR_PLLON;
  while (!(RCC_CR & RCC_CR_PLLRDY));

  // 6. Select PLL as system clock source
  RCC_CFGR &= ~RCC_CFGR_SW;
  RCC_CFGR |= RCC_CFGR_SW_PLL;
  while ((RCC_CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);
}
