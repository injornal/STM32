# STM32 Projects

A collection of firmware projects targeting **STM32F103** (ARM Cortex-M3, e.g. Blue Pill).

## Projects

| Project | Stack | Description |
| --- | --- | --- |
| [`Bare_Metal_LED_Blink`](Bare_Metal_LED_Blink) | Pure C, custom linker script & startup, `make` | Register-level firmware with 72 MHz HSE+PLL clock setup, SysTick, TIM2 interrupt, and PC13 LED blinking (1 Hz standby, fast blink on fault). |
| [`CDC_USB_Terminal`](CDC_USB_Terminal) | C/C++, STM32 HAL, USB Device CDC, CMake/Ninja | USB Virtual COM Port serial terminal with a simple line-buffered command parser (`temp` command scaffold in `cmd.cpp`). |
| [`Oled`](Oled) | C, STM32 HAL, SSD1306 I2C driver, CMake/Ninja | Reads gyroscope data over I2C1 (`MPU6050`, addr `0x69`) and displays orientation (`front` / `back`) on an SSD1306 OLED display. |

## Prerequisites

- `arm-none-eabi-gcc`
- `cmake` and `ninja` (for `CDC_USB_Terminal` and `Oled`)
- `make` and `openocd` with an ST-Link adapter (for flashing `Bare_Metal_LED_Blink`)

## Build & Flash

### Bare_Metal_LED_Blink

```sh
cd Bare_Metal_LED_Blink
make build   # build bin/blink.elf
make load    # flash via OpenOCD + ST-Link
```

### CDC_USB_Terminal / Oled

```sh
cd CDC_USB_Terminal   # or Oled
cmake --preset Debug
cmake --build --preset Debug
```

Use `--preset Release` for release builds.
