MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
timer-blink.elf: timer-blink.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os timer-blink.c -o timer-blink.elf
timer-blink.hex: timer-blink.elf
	avr-objcopy -O ihex timer-blink.elf timer-blink.hex
flash: timer-blink.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:timer-blink.hex:i
clean:
	rm -f timer-blink.elf timer-blink.hex
