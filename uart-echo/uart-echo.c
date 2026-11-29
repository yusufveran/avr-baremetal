#include <avr/io.h>


void uart_gonder(char c);
char uart_al(void);

int main(void){

    UCSR0B |= (1<<TXEN0);
    UCSR0B |= (1<<RXEN0);
    UBRR0 = 103;

    char c;

    while (1) {
        
        c = uart_al();
        if (c == '\r') {
        uart_gonder(c);
        c = '\n';
        }
        uart_gonder(c);
        
    }
}
char uart_al(void){

    while (!(UCSR0A & (1<<RXC0)));

    return UDR0;
}
void uart_gonder(char c){

    while (!(UCSR0A & (1<<UDRE0)));
    UDR0 = c; 
}