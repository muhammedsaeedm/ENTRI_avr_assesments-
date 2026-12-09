#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define MOTO_PIN PD6
#define BTN_PIN  PD2

void adc_setup(void)
{
    ADMUX = (1 << REFS0);
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

void moto_pwm_init(void)
{
    DDRD |= (1 << MOTO_PIN);
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A = 0;
}

int16_t read_lm35_temp(void)
{
    ADMUX = (ADMUX & 0xF0);  // ADC0
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));

    uint16_t adc_res = ADC;
    int16_t temp_c = (int16_t)((adc_res * 500UL) / 1024UL);
    return temp_c;
}

uint8_t calc_moto_spd(int16_t temprature)
{
    if (temprature <= 25)
    {
        return 76;
    }
    else if (temprature >= 45)
    {
        return 255;
    }
    else
    {
        uint16_t dif = (uint16_t)(temprature - 25);
        uint8_t dutty = (uint8_t)(76 + (dif * 179) / 20);
        return dutty;
    }
}

int main(void)
{
    DDRD &= ~(1 << BTN_PIN);
    PORTD |= (1 << BTN_PIN);

    adc_setup();
    moto_pwm_init();

    uint8_t sys_on = 0;
    uint8_t prev_btn = 1;

    while (1)
    {
        uint8_t curr_btn = (PIND & (1 << BTN_PIN)) ? 1 : 0;
        if (prev_btn == 1 && curr_btn == 0)
        {
            _delay_ms(30);
            if ((PIND & (1 << BTN_PIN)) == 0)
            {
                sys_on = !sys_on;

                while ((PIND & (1 << BTN_PIN)) == 0)
                {
                    _delay_ms(10);
                }
                _delay_ms(30);
            }
        }
        prev_btn = curr_btn;

        if (sys_on)
        {
            int16_t cur_temp = read_lm35_temp();
            OCR0A = calc_moto_spd(cur_temp);
        }
        else
        {
            OCR0A = 0;
        }

        _delay_ms(100);
    }

    return 0;
}
