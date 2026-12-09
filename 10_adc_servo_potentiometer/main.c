#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define SERVO_PIN PB1

void adc_setup(void)
{
    ADMUX = (1 << REFS0);
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

void servo_timr1_init(void)
{
    DDRB |= (1 << SERVO_PIN);
    TCCR1A = (1 << COM1A1) | (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << CS11);  // 50Hz phase correct PWM
    ICR1 = 20000;
    OCR1A = 1500;
}

uint16_t read_pot(void)
{
    ADMUX = (ADMUX & 0xF0);  // channel 0
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    return ADC;
}

uint16_t map_puls(uint16_t adc_v)
{
    uint32_t pls = 1000 + ((uint32_t)adc_v * 1000UL) / 1023UL;
    return (uint16_t)pls;
}

int main(void)
{
    adc_setup();
    servo_timr1_init();

    while (1)
    {
        uint16_t pot_val = read_pot();
        OCR1A = map_puls(pot_val);
        _delay_ms(20);
    }

    return 0;
}
