#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define MOTO_PWM PD6

void adc_setup(void)
{
    ADMUX = (1 << REFS0);
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

void pwm0_setup(void)
{
    DDRD |= (1 << MOTO_PWM);
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A = 0;
}

uint8_t get_pot_duty(void)
{
    ADMUX = (ADMUX & 0xF0);  // ADC0
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));

    uint16_t raw_adc = ADC;
    return (uint8_t)(raw_adc >> 2);  // 10bit to 8bit
}

int main(void)
{
    adc_setup();
    pwm0_setup();

    while (1)
    {
        uint8_t moto_duty = get_pot_duty();
        OCR0A = moto_duty;
        _delay_ms(10);
    }

    return 0;
}
