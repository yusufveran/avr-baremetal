#include <avr/io.h>
#include <util/delay.h>

void USART_Transmit(unsigned char data)
{
while (!(UCSR0A & (1<<UDRE0)));

UDR0 = data;
_delay_ms(1000);
}

int main(void){

    UCSR0B |= (1<<TXEN0);
    UBRR0 = 103;

    while (1) {
        USART_Transmit('A');
    }
}