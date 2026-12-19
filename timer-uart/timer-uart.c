#include <avr/io.h> 
#include <avr/interrupt.h>

#define BOYUT 16

volatile char tampon[BOYUT];
volatile uint8_t bas = 0;
volatile uint8_t son = 0;
volatile uint8_t deadline = 50;
volatile uint8_t sayac = 0;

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
ISR(TIMER1_COMPA_vect){

    sayac++;

    if (sayac >= deadline)
    {
       PIND = (1<<PIND7);
       sayac = 0;
    }
    
}
int main(void){
    
    DDRD |= (1<<PORTD7);
    UCSR0B |= (1<<TXEN0);
    UCSR0B |= (1<<RXEN0);
    UCSR0B |= (1<<RXCIE0);
    UBRR0 = 103;
    TIMSK1 |= (1<<OCIE1A);
    TCCR1B = (1<<WGM12) | (1<<CS11) | (1<<CS10);
    OCR1A = 2499;
    sei();

    while (1){

    
    while (bas != son)
    {
       char c = tampon[son];
       son = (son + 1) % BOYUT;
        if (c == 'h')
        {
            deadline = 10;
            uart_yazi("hizli\r\n");
        }
        else if (c == 'y')
        {
            deadline = 100;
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

