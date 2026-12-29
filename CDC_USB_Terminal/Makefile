BUILD_DIR := build/Debug

.PHONY: all build flash

all: flash

build:
	cmake --build $(BUILD_DIR)

flash: build
	openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "adapter speed 100" -c "program $(BUILD_DIR)/CDC_USB_Terminal.elf verify reset exit"

