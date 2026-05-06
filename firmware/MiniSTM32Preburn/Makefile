PROJECT := MiniSTM32Preburn
BUILD_DIR := build

CC := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
SIZE := arm-none-eabi-size

CPU_FLAGS := -mcpu=cortex-m3 -mthumb
CFLAGS := $(CPU_FLAGS) -std=c11 -Wall -Wextra -Werror -Os -ffunction-sections -fdata-sections
CFLAGS += -Isrc -DSTM32F103RCT6
LDFLAGS := $(CPU_FLAGS) -TSTM32F103RCT6_FLASH.ld -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(PROJECT).map
LDFLAGS += -nostartfiles -specs=nano.specs -specs=nosys.specs

SRCS := \
	src/startup_stm32f103rctx.s \
	src/main.c \
	src/board.c \
	src/protocol.c \
	src/actuator.c \
	src/rc_input.c \
	src/driver_control.c \
	src/throttle_adc.c

OBJS := $(patsubst src/%,$(BUILD_DIR)/%,$(SRCS:.c=.o))
OBJS := $(OBJS:.s=.o)

.PHONY: all clean flash

all: $(BUILD_DIR)/$(PROJECT).elf $(BUILD_DIR)/$(PROJECT).bin $(BUILD_DIR)/$(PROJECT).hex
	$(SIZE) $(BUILD_DIR)/$(PROJECT).elf

$(BUILD_DIR)/$(PROJECT).elf: $(OBJS) STM32F103RCT6_FLASH.ld
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf
	$(OBJCOPY) -O ihex $< $@

$(BUILD_DIR)/%.o: src/%.c
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: src/%.s
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	$(CC) $(CPU_FLAGS) -x assembler-with-cpp -c $< -o $@

flash: $(BUILD_DIR)/$(PROJECT).bin
	stm32loader -p COM3 -b 115200 -e -w -v $(BUILD_DIR)/$(PROJECT).bin

clean:
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
