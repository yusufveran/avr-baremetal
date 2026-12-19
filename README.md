# avr-baremetal

Bare metal programming on the ATmega328P: no Arduino IDE, no Arduino library.
Every peripheral is controlled by writing directly to its registers, using the
datasheet as the main reference.

This repository is a learning log. Each folder is a small, self-contained project
that builds on the previous one.

## Hardware

| Part | Details |
|---|---|
| Board | Arduino Uno compatible (clone) |
| MCU | ATmega328P, TQFP-32 package |
| Clock | 16 MHz external crystal |
| USB-serial | CH340 (`1a86:7523`) |
| Bootloader | Optiboot (STK500 v1 protocol, 115200 baud) |

## Requirements

Tested on Arch Linux.

- `avr-gcc`: cross-compiler for AVR (pulls in `avr-binutils`)
- `avr-libc`: C library and register definitions (`<avr/io.h>`)
- `avrdude`: uploads the program through the bootloader
- `make`
- `picocom`: serial terminal, for projects that talk to the computer (from `uart-tx` on)

```sh
sudo pacman -S avr-gcc avr-libc avrdude make picocom
```

Your user needs access to the serial port. On Arch the device belongs to the
`uucp` group (on Debian/Ubuntu/Mint it is `dialout`):

```sh
sudo usermod -aG uucp $USER   # then log out and log back in
```

### Editor setup (optional)

The repository includes a `.clangd` file so that editors using clangd (for
example VS Code with the clangd extension) find the AVR headers and treat the
code as ATmega328P code. It only affects the editor, not the build.

## Usage

Each project has its own `Makefile`:

```sh
cd blink
make flash    # compile, convert to Intel HEX and upload
make clean    # remove build outputs (.elf, .hex)
```

Settings such as the port can be overridden from the command line:

```sh
make flash PORT=/dev/ttyUSB1
```

## Projects

| Folder | Description | Concepts |
|---|---|---|
| [`blink`](blink/) | Blinks the onboard LED (PB5): 2 s on, 2 s off | `DDRx` / `PORTx`, set and clear bit patterns, `_delay_ms`, cross-compiling, Makefile |
| [`blinkd7`](blinkd7/) | Blinks an external LED on D7 (PD7) through a 220 Ω resistor: 100 ms on, 100 ms off | Moving to another port, LED polarity, current-limiting resistor (Ohm's law, 40 mA pin limit), breadboard |
| [`button`](button/) | Lights the LED on D7 (PD7) while a push button on D4 (PD4) is pressed. External 10 kΩ pull-up to 5V, button to GND (active low) | Reading inputs with `PINx`, masking with `&`, floating pins, pull-up resistors, clearing bits with `&= ~` |
| [`button-internal`](button-internal/) | Same as `button`, but uses the ATmega328P's internal pull-up instead of the external 10 kΩ resistor | Internal pull-up (`DDxn = 0`, `PORTxn = 1`), the "Configuring the Pin" table, `PUD` bit in `MCUCR`, source vs sink current, `!` vs `~` |
| [`button-toggle`](button-toggle/) | Each press of the button on D4 toggles the LED on D7. The button is sampled every 50 ms to ignore contact bounce | Edge detection (keeping the previous reading), toggling an output by writing 1 to `PINx`, button bounce, debouncing with `_delay_ms`, the cost of busy-waiting |
| [`timer-blink`](timer-blink/) | Blinks the LED on D7 every second (1 s on, 1 s off) using Timer1 instead of `_delay_ms`. The program polls the compare match flag | 16-bit Timer1, prescaler (`CS12:0`, /1024), CTC mode (`WGM12`, mode 4), `OCR1A` as TOP and the off-by-one (`15624`), `OCF1A` flag in `TIFR1` cleared by writing 1, polling vs. waiting |
| [`timer-interrupt`](timer-interrupt/) | Same 1 s blink on D7 as `timer-blink`, but the toggle happens in an interrupt service routine and the main loop is empty | Interrupt vector table (vector 12, `TIMER1 COMPA`), `OCIE1A` in `TIMSK1`, global interrupt enable (`I` bit in `SREG`, `sei()`), `ISR(TIMER1_COMPA_vect)` from `<avr/interrupt.h>`, flag cleared automatically by hardware, pending flags (one event kept, not counted) |
| [`isr-volatile`](isr-volatile/) | The Timer1 interrupt increments a counter every second; `main` waits until it reaches 5 and then turns on the LED on D7. Without `volatile` the LED never turns on | Sharing a variable between an ISR and `main`, how `-Os` keeps a value in a register and never rereads it, `volatile`, `uint8_t` vs. `int` (fixed width, single-instruction access on an 8-bit CPU), reading the compiler's output with `avr-objdump -d` |
| [`isr-counter`](isr-counter/) | Toggles the LED on D7 every 3 s (3 s on, 3 s off) while the timer interrupt still fires every second. The ISR only counts seconds; `main` toggles the LED and resets the counter | Longer periods by counting interrupts instead of changing `OCR1A`, splitting work between the ISR and `main`, a `volatile` counter written by both, checking a condition that a fast loop sees thousands of times per second |
| [`uart-tx`](uart-tx/) | Sends the letter `A` to the computer once per second over the USB serial port (9600 baud, 8N1). View it with `picocom -b 9600 /dev/ttyUSB0` | Asynchronous serial (no clock line), baud rate formula and `UBRR0 = 103`, baud error (0.2% at 9600 vs. -3.5% at 115200), frame format (start bit, 8 data bits, no parity, 1 stop bit) and `UCSZ0` defaults, `TXEN0` in `UCSR0B`, waiting for `UDRE0` in `UCSR0A` before writing `UDR0`, what a baud mismatch looks like |
| [`uart-string`](uart-string/) | Sends the line `merhaba` to the computer once per second | Sending a C string byte by byte until the `'\0'` terminator (and why `sizeof` would also send the terminator), `\r` vs. `\n` line endings on a raw serial link, each byte taking about 1 ms at 9600 baud |
| [`uart-echo`](uart-echo/) | Sends back every byte it receives from the computer, so what you type in picocom appears on the screen. Enter (`\r`) is answered with `\r\n` | Receiving with `RXEN0` and the `RXC0` flag, `UDR0` as two separate buffers (read = receive, write = transmit), returning a byte from a function and passing it to another, the Enter key sending `\r`, single-quote character constants vs. strings, why delays in the loop make the 2-byte receive buffer overflow |
| [`uart-command`](uart-command/) | Controls the LED on D7 with single-character commands from the computer: `1` turns it on, `0` turns it off, `a` toggles it. Each command is answered with a line (`LED acik`, `LED kapali`, `LED degisti`), any other character with `?` | Choosing an action from the received byte (`if` / `else if`), ASCII `'1'` vs. the number `1`, `PORTx &= ~` vs. `PORTx &=`, writing `PINx` with `=` and not `\|=` (read-modify-write toggles every pin that reads 1), `'?'` (a character) vs. `"?"` (the address of a string), reusing `uart_gonder` inside the string function, non-ASCII keys (`ç`, `ş`, ...) arriving as 2 UTF-8 bytes |
| [`uart-rx-interrupt`](uart-rx-interrupt/) | The LED on D7 blinks continuously while commands arrive through the USART receive interrupt: `h` makes it blink fast (100 ms), `y` slow (1 s). Each command is answered with a line, Enter is ignored, any other character gets `?` | Why a blocking receive freezes everything else, `RXCIE0` and `ISR(USART_RX_vect)` (finding the vector name in avr-libc, old `SIG_...` names), the receive flag is cleared only by reading `UDR0` (unlike Timer1's flag, which clears when the ISR is entered, so forgetting to read it re-enters the ISR forever), a short ISR that only stores the byte and sets a `volatile` flag, `_delay_ms` needing a constant (a loop of 10 ms steps instead), receiving immediately vs. handling late (checking the flag inside the delay loop), `continue` skipping the flag reset, one variable holding only the last byte |
| [`uart-ring-buffer`](uart-ring-buffer/) | Same blink and `h` / `y` commands as `uart-rx-interrupt`, but received bytes wait in a 16-byte ring buffer, so pasting `hyhyhyhyhy` into picocom gets all 10 answers (the single-variable version answers once) | Why typing by hand never loses bytes but pasting does (bytes about 1 ms apart at 9600 baud vs. a 10 ms delay step and ~7 ms to send each answer), ring buffer with a head index written by the ISR and a tail index read by `main`, empty (`bas == son`) vs. full (next head equals tail, one slot always left free), wrapping with `% BOYUT`, computing the next index before checking for room, always reading `UDR0` even when the buffer is full, `while` instead of `if` to drain every waiting byte, `uint8_t` indices read in one instruction, writing past the end of an array (buffer overflow, not a memory leak) |
| [`timer-uart`](timer-uart/) | Same `h` / `y` commands and ring buffer as `uart-ring-buffer`, but the LED is driven by a Timer1 interrupt every 10 ms and there is no `_delay_ms` left: `main` only drains the buffer. Blink period is 500 ms at start, 100 ms after `h`, 1 s after `y` | Two interrupts in one program, changing speed by changing `OCR1A` vs. counting fixed ticks in the ISR, why moving the compare value below the running counter freezes the LED for one full 16-bit wrap (~3 s), the same trap with `==` in a software counter and why `>=` fixes it, choosing a prescaler for an exact 10 ms tick (/64 and `2499`; /1024 gives 155.25), Timer1's clock select vs. the system clock prescaler `CLKPR` (which would slow the whole chip, UART included), interrupt priority by vector number, the global interrupt bit cleared inside an ISR so a second interrupt waits as a pending flag (one per source), keeping ISRs short |

## Troubleshooting

- **`/dev/ttyUSB0` does not appear:** check `sudo dmesg -w` while plugging in
  the board. If the device is detected but no `ttyUSB` is created, make sure the
  `ch341` module can load: after a kernel update, `uname -r` must match a folder
  in `/usr/lib/modules`. Rebooting fixes the mismatch.
- **`Permission denied` on the port:** your user is not in the `uucp` group yet,
  or you have not logged out since adding it.
- **`make flash` fails while `picocom` is open:** only one program can use the
  serial port at a time. Quit picocom (`Ctrl+A`, then `Ctrl+X`) before flashing.
- **`not in sync` from avrdude:** try `-b 57600`; some clones ship with the old
  bootloader.

## References

- [ATmega328P datasheet](https://www.microchip.com/en-us/product/atmega328p) (Microchip)
- [avr-libc documentation](https://avrdudes.github.io/avr-libc/)
