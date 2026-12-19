MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
timer-uart.elf: timer-uart.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os timer-uart.c -o timer-uart.elf
timer-uart.hex: timer-uart.elf
	avr-objcopy -O ihex timer-uart.elf timer-uart.hex
flash: timer-uart.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:timer-uart.hex:i
clean:
	rm -f timer-uart.elf timer-uart.hex