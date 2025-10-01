# 🔹 Project name (without extension)
PROJECT = main

# 🔹 MCU and clock speed
MCU = atmega328p
F_CPU = 16000000UL

# 🔹 Serial upload settings (for Arduino Uno/Nano)
PORT = COM5
PROGRAMMER = arduino
BAUD = 115200

# 🔹 Tools
CC = avr-gcc
OBJCOPY = avr-objcopy
AVRDUDE = avrdude

# 🔹 Compiler flags
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall

# 🔹 Build rules
all: $(PROJECT).hex

$(PROJECT).elf: $(PROJECT).c
	$(CC) $(CFLAGS) $< -o $@

$(PROJECT).hex: $(PROJECT).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

upload: $(PROJECT).hex
	$(AVRDUDE) -c $(PROGRAMMER) -P $(PORT) -b $(BAUD) -p $(MCU) -U flash:w:$<:i

clean:
	$(RM) $(PROJECT).elf $(PROJECT).hex
