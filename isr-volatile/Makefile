MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
isr-volatile.elf: isr-volatile.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os isr-volatile.c -o isr-volatile.elf
isr-volatile.hex: isr-volatile.elf
	avr-objcopy -O ihex isr-volatile.elf isr-volatile.hex
flash: isr-volatile.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:isr-volatile.hex:i
clean:
	rm -f isr-volatile.elf isr-volatile.hex