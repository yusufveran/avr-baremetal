MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
button-toggle.elf: button-toggle.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os button-toggle.c -o button-toggle.elf
button-toggle.hex: button-toggle.elf
	avr-objcopy -O ihex button-toggle.elf button-toggle.hex
flash: button-toggle.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:button-toggle.hex:i
clean:
	rm -f button-toggle.elf button-toggle.hex