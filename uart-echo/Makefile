MCU = atmega328p
F_CPU = 16000000UL
PORT = /dev/ttyUSB0

.PHONY: flash clean
 
uart-echo.elf: uart-echo.c
	avr-gcc -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os uart-echo.c -o uart-echo.elf
uart-echo.hex: uart-echo.elf
	avr-objcopy -O ihex uart-echo.elf uart-echo.hex
flash: uart-echo.hex
	avrdude -c arduino -p m328p -P $(PORT) -b 115200 -U flash:w:uart-echo.hex:i
clean:
	rm -f uart-echo.elf uart-echo.hex