MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
button-internal.elf: button-internal.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os button-internal.c -o button-internal.elf
button-internal.hex: button-internal.elf
	avr-objcopy -O ihex button-internal.elf button-internal.hex
flash: button-internal.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:button-internal.hex:i
clean:
	rm -f button-internal.elf button-internal.hex