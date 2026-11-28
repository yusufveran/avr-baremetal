#include <avr/io.h>
#include <util/delay.h>

int main(void){

    DDRD |= (1<<7);
    DDRD &= ~(1<<4);

    PORTD |= (1<<4); 

    int onceki = 1;
    
    while (1) {

        int simdi = PIND & (1<< 4);
        if (onceki != 0 && simdi != 16) {
        
            PIND = (1<<7); 
        }
        _delay_ms(50);
        onceki = simdi;
    }



}