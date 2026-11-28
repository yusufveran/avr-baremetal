#include <avr/io.h>
#include <util/delay.h>

int main(void){

    DDRD |= (1<<7); //PD7 çıkış yapıldı
    DDRD &= ~(1<<4); //PD4 giriş yapıldı

    PORTD &= ~(1<<4); //pull-up kapatıldı

    while (1) {
    
        if (!(PIND & (1<<4))) {
            PORTD |= (1<<7);
        }

        else{
        
            PORTD &= ~(1<<7);
        }
    }


}