#include <avr/io.h>

#define GRN_PIN  PB0
#define ORNG_PIN PB1
#define RED_PIN  PB2

void timr1_init(void)
{
    TCCR1A = 0x00;
    TCCR1B = (1 << WGM12) | (1 << CS12) | (1 << CS10); // CTC, prescaler 1024
    OCR1A = 15624;  // 1 sec
    TCNT1 = 0;
    TIFR1 |= (1 << OCF1A);
}

void wait_secs(uint8_t sec)
{
    for (uint8_t i = 0; i < sec; i++)
    {
        while (!(TIFR1 & (1 << OCF1A)));
        TIFR1 |= (1 << OCF1A);
    }
}

void glow_led(uint8_t pin_no)
{
    PORTB &= ~((1 << GRN_PIN) | (1 << ORNG_PIN) | (1 << RED_PIN));
    PORTB |= (1 << pin_no);
}

int main(void)
{
    DDRB |= (1 << GRN_PIN) | (1 << ORNG_PIN) | (1 << RED_PIN);

    timr1_init();

    while (1)
    {
        glow_led(GRN_PIN);
        wait_secs(10);

        glow_led(ORNG_PIN);
        wait_secs(3);

        glow_led(RED_PIN);
        wait_secs(10);
    }

    return 0;
}
