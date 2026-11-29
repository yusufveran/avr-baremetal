#include <avr/io.h>
#include <util/delay.h>

void uart_yazi(const char *s)
{
int i = 0;

while (s[i] != '\0') {

    while (!(UCSR0A & (1<<UDRE0)));

    UDR0 = s[i++];
    
}

}


int main(void){

    UCSR0B |= (1<<TXEN0);
    UBRR0 = 103;

    while (1) 
    {
        uart_yazi("merhaba\r\n");
        _delay_ms(1000);
    }
}