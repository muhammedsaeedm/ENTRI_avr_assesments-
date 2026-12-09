#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define RED_LED   PB0
#define GRN_LED   PB1
#define BTN_PIN   PD2

int main(void)
{
    DDRB |= (1 << RED_LED) | (1 << GRN_LED);
    DDRD &= ~(1 << BTN_PIN);
    PORTD |= (1 << BTN_PIN);   // pullup

    uint8_t led_stat = 0;      // 0 = red, 1 = green
    PORTB |= (1 << RED_LED);
    PORTB &= ~(1 << GRN_LED);

    uint8_t prev_btn = 1;

    while (1)
    {
        uint8_t curr_btn = (PIND & (1 << BTN_PIN)) ? 1 : 0;

        if (prev_btn == 1 && curr_btn == 0)
        {
            _delay_ms(30);  // debounce
            if ((PIND & (1 << BTN_PIN)) == 0)
            {
                if (led_stat == 0)
                {
                    led_stat = 1;
                    PORTB &= ~(1 << RED_LED);
                    PORTB |= (1 << GRN_LED);
                }
                else
                {
                    led_stat = 0;
                    PORTB &= ~(1 << GRN_LED);
                    PORTB |= (1 << RED_LED);
                }

                while ((PIND & (1 << BTN_PIN)) == 0)
                {
                    _delay_ms(10);
                }
                _delay_ms(30);
            }
        }

        prev_btn = curr_btn;
    }

    return 0;
}
