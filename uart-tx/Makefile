MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
uart-tx.elf: uart-tx.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os uart-tx.c -o uart-tx.elf
uart-tx.hex: uart-tx.elf
	avr-objcopy -O ihex uart-tx.elf uart-tx.hex
flash: uart-tx.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:uart-tx.hex:i
clean:
	rm -f uart-tx.elf uart-tx.hex