#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define PWM_PIN PD6
#define BTN_PIN PD2

uint8_t dutty_vals[4] = {64, 128, 191, 255};

void pwm0_init(void)
{
    DDRD |= (1 << PWM_PIN);
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);  // prescaler 64
    OCR0A = dutty_vals[0];
}

int main(void)
{
    DDRD &= ~(1 << BTN_PIN);
    PORTD |= (1 << BTN_PIN);

    pwm0_init();

    uint8_t levl = 0;
    uint8_t prev_btn = 1;

    while (1)
    {
        uint8_t btn_now = (PIND & (1 << BTN_PIN)) ? 1 : 0;

        if (prev_btn == 1 && btn_now == 0)
        {
            _delay_ms(30);
            if ((PIND & (1 << BTN_PIN)) == 0)
            {
                levl = (levl + 1) % 4;
                OCR0A = dutty_vals[levl];

                while ((PIND & (1 << BTN_PIN)) == 0)
                {
                    _delay_ms(10);
                }
                _delay_ms(30);
            }
        }

        prev_btn = btn_now;
    }

    return 0;
}
