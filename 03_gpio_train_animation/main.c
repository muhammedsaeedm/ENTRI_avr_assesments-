#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define DELY_MS 150

int main(void)
{
    DDRD |= (1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5) | (1 << PD6) | (1 << PD7);
    DDRB |= (1 << PB0) | (1 << PB1);

    while (1)
    {
        for (uint8_t i = 2; i <= 7; i++)
        {
            PORTB &= ~((1 << PB0) | (1 << PB1));
            PORTD = (PORTD & 0x03) | (1 << i);
            _delay_ms(DELY_MS);
        }
        PORTD &= 0x03;

        for (uint8_t j = 0; j <= 1; j++)
        {
            PORTB = (1 << j);
            _delay_ms(DELY_MS);
        }
        PORTB &= ~((1 << PB0) | (1 << PB1));
    }

    return 0;
}
