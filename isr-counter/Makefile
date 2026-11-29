MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
isr-counter.elf: isr-counter.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os isr-counter.c -o isr-counter.elf
isr-counter.hex: isr-counter.elf
	avr-objcopy -O ihex isr-counter.elf isr-counter.hex
flash: isr-counter.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:isr-counter.hex:i
clean:
	rm -f isr-counter.elf isr-counter.hex