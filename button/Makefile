MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
button.elf: button.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os button.c -o button.elf
button.hex: button.elf
	avr-objcopy -O ihex button.elf button.hex
flash: button.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:button.hex:i
clean:
	rm -f button.elf button.hex