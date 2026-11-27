#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    DDRB |= (1<<5); // 2. PB5'i çıkış yap (hangi register, hangi kalıp?)

    while (1) {
        PORTB |= (1<<5); // 3. LED'i yak
        _delay_ms(2000); // 4. Bekle
        PORTB &=~(1<<5); // 5. LED'i söndür
        _delay_ms(2000); // 6. Bekle
    }
}