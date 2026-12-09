#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#define GRN_PIN  PB0
#define ORNG_PIN PB1
#define RED_PIN  PB2
#define BTN_INT0 PD2

volatile uint8_t emergncy_flag = 0;

ISR(INT0_vect)
{
    emergncy_flag = 1;
}

void set_trafic(uint8_t pin)
{
    PORTB &= ~((1 << GRN_PIN) | (1 << ORNG_PIN) | (1 << RED_PIN));
    PORTB |= (1 << pin);
}

void dlay_sec(uint8_t sec)
{
    while (sec--)
    {
        for (uint8_t i = 0; i < 10; i++)
        {
            _delay_ms(100);
        }
    }
}

void int0_setup(void)
{
    DDRD &= ~(1 << BTN_INT0);
    PORTD |= (1 << BTN_INT0);

    EICRA |= (1 << ISC01);
    EICRA &= ~(1 << ISC00);   // falling edge

    EIFR |= (1 << INTF0);
    EIMSK |= (1 << INT0);
}

int main(void)
{
    DDRB |= (1 << GRN_PIN) | (1 << ORNG_PIN) | (1 << RED_PIN);

    int0_setup();
    sei();

    while (1)
    {
        set_trafic(GRN_PIN);
        dlay_sec(10);

        if (emergncy_flag)
        {
            emergncy_flag = 0;
            continue;
        }

        set_trafic(ORNG_PIN);
        dlay_sec(3);

        if (emergncy_flag)
        {
            emergncy_flag = 0;
            continue;
        }

        set_trafic(RED_PIN);
        dlay_sec(10);

        if (emergncy_flag)
        {
            emergncy_flag = 0;
            set_trafic(GRN_PIN);
            dlay_sec(10);
        }
    }

    return 0;
}
