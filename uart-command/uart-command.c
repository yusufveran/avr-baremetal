#include <avr/io.h> 

char uart_al(void){

    while (!(UCSR0A & (1<<RXC0)));

    return UDR0;
}
void uart_gonder(char c){

    while (!(UCSR0A & (1<<UDRE0)));
    UDR0 = c; 
}
void uart_yazi(const char *s)
{
int i = 0;

while (s[i] != '\0') {

    uart_gonder(s[i++]);
    
}
}

int main(void){

    DDRD |= (1<<PORTD7);
    UCSR0B |= (1<<TXEN0);
    UCSR0B |= (1<<RXEN0);
    UBRR0 = 103;

    char c;

    while (1) {
        
        c = uart_al();
        if (c == '\r') {
        uart_gonder(c);
        c = '\n';
        uart_gonder(c);
        }
        else
        {   
            if (c == '1')
            {
                PORTD |= (1<<PORTD7);
                uart_yazi("LED acik\r\n");
            }
            else if (c == '0')
            {
                PORTD &= ~(1<<PORTD7);
                uart_yazi("LED kapali\r\n");
            }
            else if (c == 'a')
            {
                PIND = (1<<PIND7);
                uart_yazi("LED degisti\r\n");
            }
            else
            {
                uart_yazi("?\r\n");
            }
            
        }
        
    }
}