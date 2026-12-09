#include <avr/io.h>
#include <avr/interrupt.h>

#define STAT_LED  PB1
#define HBEAT_LED PB2

ISR(TIMER1_COMPA_vect)
{
    PORTB ^= (1 << STAT_LED);
}

ISR(TIMER2_COMPA_vect)
{
    static uint8_t tck_cnt = 0;

    tck_cnt++;
    if (tck_cnt >= 250)
    {
        tck_cnt = 0;
        PORTB ^= (1 << HBEAT_LED);
    }
}

void timr1_setup(void)
{
    TCCR1A = 0x00;
    TCCR1B = (1 << WGM12) | (1 << CS12) | (1 << CS10);
    OCR1A = 31249;   // 2s
    TCNT1 = 0;
    TIMSK1 |= (1 << OCIE1A);
}

void timr2_setup(void)
{
    TCCR2A = (1 << WGM21);
    TCCR2B = (1 << CS22) | (1 << CS21);
    OCR2A = 124;     // 2ms tick
    TCNT2 = 0;
    TIMSK2 |= (1 << OCIE2A);
}

int main(void)
{
    DDRB |= (1 << STAT_LED) | (1 << HBEAT_LED);
    PORTB &= ~((1 << STAT_LED) | (1 << HBEAT_LED));

    timr1_setup();
    timr2_setup();
    sei();

    while (1)
    {
    }

    return 0;
}
