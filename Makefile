MCU = atmega328p
F_CPU = 16000000UL
CC = avr-gcc
OBJCOPY = avr-objcopy
CLFAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=c11 -Iinclude
LDFLAGS = -mmcu=$(MCU)

TARGET = scheduler
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

all: $(TARGET).hex

$(TARGET).elf: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

%.o: %.c
	$(CC) $(CLFAGS) -c $< -o $@

clean:
	rm -f src/*.o *.elf *.hex

flash:
	avrdude -c arduino -p m32p -P /dev/ttyUSB0 -b 115200 -U flash:w:$(TARGET).hex:i