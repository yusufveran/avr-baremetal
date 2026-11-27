MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
blinkd7.elf: blinkd7.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os blinkd7.c -o blinkd7.elf
blinkd7.hex: blinkd7.elf
	avr-objcopy -O ihex blinkd7.elf blinkd7.hex
flash: blinkd7.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:blinkd7.hex:i
clean:
	rm -f blinkd7.elf blinkd7.hex