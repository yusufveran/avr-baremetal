MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
timer-interrupt.elf: timer-interrupt.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os timer-interrupt.c -o timer-interrupt.elf
timer-interrupt.hex: timer-interrupt.elf
	avr-objcopy -O ihex timer-interrupt.elf timer-interrupt.hex
flash: timer-interrupt.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:timer-interrupt.hex:i
clean:
	rm -f timer-interrupt.elf timer-interrupt.hex