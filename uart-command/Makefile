MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
uart-command.elf: uart-command.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os uart-command.c -o uart-command.elf
uart-command.hex: uart-command.elf
	avr-objcopy -O ihex uart-command.elf uart-command.hex
flash: uart-command.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:uart-command.hex:i
clean:
	rm -f uart-command.elf uart-command.hex