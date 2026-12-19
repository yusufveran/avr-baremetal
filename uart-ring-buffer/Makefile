MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
uart-ring-buffer.elf: uart-ring-buffer.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os uart-ring-buffer.c -o uart-ring-buffer.elf
uart-ring-buffer.hex: uart-ring-buffer.elf
	avr-objcopy -O ihex uart-ring-buffer.elf uart-ring-buffer.hex
flash: uart-ring-buffer.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:uart-ring-buffer.hex:i
clean:
	rm -f uart-ring-buffer.elf uart-ring-buffer.hex