#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define BTN_PIN PD2

void show_leds(uint8_t cnt)
{
    PORTB = (PORTB & ~0x0F) | (cnt & 0x0F);
}

int main(void)
{
    DDRB |= 0x0F;             // PB0-PB3 output
    DDRD &= ~(1 << BTN_PIN);  // PD2 input
    PORTD |= (1 << BTN_PIN);

    uint8_t countr = 0;
    show_leds(countr);

    uint8_t last_btn = 1;

    while (1)
    {
        uint8_t btn_val = (PIND & (1 << BTN_PIN)) ? 1 : 0;

        if (last_btn == 1 && btn_val == 0)
        {
            _delay_ms(30);
            if ((PIND & (1 << BTN_PIN)) == 0)
            {
                countr = (countr + 1) & 0x0F;
                show_leds(countr);

                while ((PIND & (1 << BTN_PIN)) == 0)
                {
                    _delay_ms(10);
                }
                _delay_ms(30);
            }
        }

        last_btn = btn_val;
    }

    return 0;
}
