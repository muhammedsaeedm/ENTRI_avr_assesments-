#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

void dlay_sec(uint8_t secs)
{
    while (secs--)
    {
        for (uint8_t i = 0; i < 10; i++)
        {
            _delay_ms(100);
        }
    }
}

int main(void)
{
    DDRD |= (1 << PD5);  // PD5 output

    while (1)
    {
        PORTD |= (1 << PD5);
        dlay_sec(3);

        PORTD &= ~(1 << PD5);
        dlay_sec(5);
    }

    return 0;
}
