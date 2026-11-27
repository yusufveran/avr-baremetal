MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
blink.elf: blink.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os blink.c -o blink.elf
blink.hex: blink.elf
	avr-objcopy -O ihex blink.elf blink.hex
flash: blink.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:blink.hex:i
clean:
	rm -f blink.elf blink.hex
