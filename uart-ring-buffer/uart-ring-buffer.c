#include <avr/io.h> 
#include <avr/interrupt.h>
#include <util/delay.h>

#define BOYUT 16

volatile char tampon[BOYUT];
volatile uint8_t bas = 0;
volatile uint8_t son = 0;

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
ISR(USART_RX_vect){
    
    char c = UDR0;
    uint8_t sonraki = (bas + 1) % BOYUT;
    if (sonraki != son)
    {
        tampon[bas] = c;
        bas = sonraki;
    }
    


}
int main(void){
    
    DDRD |= (1<<PORTD7);
    UCSR0B |= (1<<TXEN0);
    UCSR0B |= (1<<RXEN0);
    UCSR0B |= (1<<RXCIE0);
    UBRR0 = 103;
    sei();

    uint8_t sure = 50;
    while (1){

    PIND = (1<<PIND7);
    for (uint8_t i = 0; i < sure && bas == son; i++) _delay_ms(10);
    
    while (bas != son)
    {
       char c = tampon[son];
       son = (son + 1) % BOYUT;
        if (c == 'h')
        {
            sure = 10;
            uart_yazi("hizli\r\n");
        }
        else if (c == 'y')
        {
            sure = 100;
            uart_yazi("yavas\r\n");
        }
        else if (c == '\r')
        {
          
        }
        else
        {
            uart_yazi("?\r\n");
        }
    }
    
    
}
}

