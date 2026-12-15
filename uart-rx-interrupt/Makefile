MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
uart-rx-interrupt.elf: uart-rx-interrupt.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os uart-rx-interrupt.c -o uart-rx-interrupt.elf
uart-rx-interrupt.hex: uart-rx-interrupt.elf
	avr-objcopy -O ihex uart-rx-interrupt.elf uart-rx-interrupt.hex
flash: uart-rx-interrupt.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:uart-rx-interrupt.hex:i
clean:
	rm -f uart-rx-interrupt.elf uart-rx-interrupt.hex