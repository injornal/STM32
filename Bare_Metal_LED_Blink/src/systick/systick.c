#include <stdint.h>
// System timer registers
#define SYST_CSR (*(volatile uint32_t*)0xE000E010)
#define SYST_CSR_ENABLE (1u << 0)
#define SYST_CSR_TICKINT (1u << 1)
#define SYST_CSR_CLKSOURCE (1u << 2)
#define SYST_RVR (*(volatile uint32_t*)0xE000E014)
#define SYST_CVR (*(volatile uint32_t*)0xE000E018)
#define SYST_CALIB (*(volatile uint32_t*)0xE000E01C)
#define SCB_SHPR2 (*(volatile uint32_t*)0xE000ED1C)
#define CLOCK_FREQ 72000000

void systick_init(void) {
  SYST_RVR = CLOCK_FREQ / 1000 - 1;  // Set reload value for 1ms tick
  SYST_CVR = 0;                      // Clear current value
  SYST_CSR = SYST_CSR_ENABLE | SYST_CSR_TICKINT | SYST_CSR_CLKSOURCE;
}

static volatile uint32_t systick_counter = 0;
void systick_handler(void) { ++systick_counter; }
