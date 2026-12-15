/*Receive complete:RXC0 bayrağı buffer da 
data olup olmadığını kontrol ediyor interrupt ı açmak için 
ise;UCSR0B registerında RXCIE0 bitini açmalıyız*/
/*USART,RX:receive in tamamlandığına dair işaret*/
/*ISR(USART_RX_vect)*/

#include <avr/io.h> 
#include <avr/interrupt.h>
#include <util/delay.h>

volatile char gelen;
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
    
    sayac = 1;

    gelen = UDR0;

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
    for (uint8_t i = 0; i < sure && sayac == 0; i++) _delay_ms(10);
    
    if (sayac)
    {

        if (gelen == 'h')
        {
            sure = 10;
            uart_yazi("hizli\r\n");
        }
        else if (gelen == 'y')
        {
            sure = 100;
            uart_yazi("yavas\r\n");
        }
        else if (gelen == '\r')
        {
          
        }
        else
        {
            uart_yazi("?\r\n");
        }
        sayac = 0;
    }
    
}
}

