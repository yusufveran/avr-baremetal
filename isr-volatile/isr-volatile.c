#include <avr/interrupt.h>
#include <avr/io.h>

volatile uint8_t sayac = 0;

ISR(TIMER1_COMPA_vect);

int main(void){

    TIMSK1 |= (1<<OCIE1A);
    TCCR1B = (1<<WGM12) | (1<<CS12) | (1<<CS10);
    OCR1A = 15624;
    DDRD |= (1<<7);
    sei();

    while (1) {
        if (sayac == 5) {
        
            PORTD |= (1<<7);
            break;
        }
    
    }

    while (1);
}

ISR(TIMER1_COMPA_vect){

    sayac++;

}