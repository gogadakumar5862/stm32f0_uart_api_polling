CC=arm-none-eabi-gcc
OBJCOPY=arm-none-eabi-objcopy

CFLAGS=-mcpu=cortex-m0 -mthumb -O0 -Wall -DSTM32F051x8 \
       -I./ \
	   -IDrivers/CMSIS/Include \
	   -IDrivers/CMSIS/Device/ST/STM32F0xx/Include 

#LDFLAGS=-Tstm32g474re.ld -nostdlib -Wl,--gc-sections,-Map=blinky.map


LDFLAGS=-Tstm32f051r8t6.ld -nostdlib -Wl,--gc-sections,-Map=uart_api_polling.map -lc -lgcc -lnosys
SRCS = src/main.c \
       stm32f0xx_usart_driver.c \
       stm32f0xx_gpio_driver.c \
       stm32f0xx_rcc_driver.c \
       startup_stm32f051r8t6.c \
       Drivers/CMSIS/Device/ST/STM32F0xx/Source/Templates/system_stm32f0xx.c

OBJS = $(SRCS:.c=.o)

# Default target: build ELF + HEX + BIN
all: uart_api_polling.elf uart_api_polling.hex uart_api_polling.bin

# Link step
uart_api_polling.elf: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# Convert ELF -> HEX
uart_api_polling.hex: uart_api_polling.elf
	$(OBJCOPY) -O ihex $< $@

# Convert ELF -> BIN
uart_api_polling.bin: uart_api_polling.elf
	$(OBJCOPY) -O binary $< $@

# Compile C -> object
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up
clean:
	rm -f $(OBJS) uart_api_polling.elf uart_api_polling.hex uart_api_polling.bin uart_api_polling.map

