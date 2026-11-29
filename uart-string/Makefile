MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
uart-string.elf: uart-string.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os uart-string.c -o uart-string.elf
uart-string.hex: uart-string.elf
	avr-objcopy -O ihex uart-string.elf uart-string.hex
flash: uart-string.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:uart-string.hex:i
clean:
	rm -f uart-string.elf uart-string.hex