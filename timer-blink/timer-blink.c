#include <avr/io.h>

int main(void){

    DDRD |= (1<<7); //D7 output yapıldı
    TCCR1B = (1<<WGM12) | (1<<CS12) | (1<<CS10);
    OCR1A = 15624;

    while (1) {

        if (TIFR1 & (1<<1)) {
        
            TIFR1 = (1<<OCF1A);
            PIND = (1<<7);

        }

    }

}