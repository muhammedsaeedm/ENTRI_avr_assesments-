#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>

#define LCD_RS PB0
#define LCD_EN PB1
#define LCD_D4 PD4
#define LCD_D5 PD5
#define LCD_D6 PD6
#define LCD_D7 PD7

#define BTN_PIN PD2

void lcd_pulse(void)
{
    PORTB |= (1 << LCD_EN);
    _delay_us(1);
    PORTB &= ~(1 << LCD_EN);
    _delay_us(100);
}

void lcd_nibble(uint8_t nib)
{
    PORTD &= ~((1 << LCD_D4) | (1 << LCD_D5) | (1 << LCD_D6) | (1 << LCD_D7));

    if (nib & (1 << 0)) PORTD |= (1 << LCD_D4);
    if (nib & (1 << 1)) PORTD |= (1 << LCD_D5);
    if (nib & (1 << 2)) PORTD |= (1 << LCD_D6);
    if (nib & (1 << 3)) PORTD |= (1 << LCD_D7);

    lcd_pulse();
}

void lcd_cmd(uint8_t cmd)
{
    PORTB &= ~(1 << LCD_RS);
    lcd_nibble(cmd >> 4);
    lcd_nibble(cmd & 0x0F);
    _delay_ms(2);
}

void lcd_char(uint8_t dat)
{
    PORTB |= (1 << LCD_RS);
    lcd_nibble(dat >> 4);
    lcd_nibble(dat & 0x0F);
    _delay_us(100);
}

void lcd_cursr(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_cmd(addr);
}

void lcd_str(const char *s)
{
    while (*s)
    {
        lcd_char((uint8_t)*s++);
    }
}

void lcd_setup(void)
{
    DDRB |= (1 << LCD_RS) | (1 << LCD_EN);
    DDRD |= (1 << LCD_D4) | (1 << LCD_D5) | (1 << LCD_D6) | (1 << LCD_D7);

    _delay_ms(50);

    lcd_nibble(0x03);
    _delay_ms(5);
    lcd_nibble(0x03);
    _delay_us(150);
    lcd_nibble(0x03);
    _delay_ms(1);
    lcd_nibble(0x02);

    lcd_cmd(0x28);
    lcd_cmd(0x0C);
    lcd_cmd(0x01);
    _delay_ms(2);
    lcd_cmd(0x06);
}

void show_countr(uint32_t cnt)
{
    char bufr[12];
    snprintf(bufr, sizeof(bufr), "%09lu", (unsigned long)cnt);
    lcd_cursr(1, 3);
    lcd_str(bufr);
}

uint16_t get_btn_duraton(void)
{
    if (PIND & (1 << BTN_PIN))
    {
        return 0;
    }

    _delay_ms(20);
    if (PIND & (1 << BTN_PIN))
    {
        return 0;
    }

    uint16_t pres_ms = 0;

    while ((PIND & (1 << BTN_PIN)) == 0)
    {
        _delay_ms(10);
        pres_ms += 10;

        if (pres_ms >= 2500)
        {
            break;
        }
    }

    while ((PIND & (1 << BTN_PIN)) == 0)
    {
        _delay_ms(10);
    }
    _delay_ms(30);

    return pres_ms;
}

int main(void)
{
    DDRD &= ~(1 << BTN_PIN);
    PORTD |= (1 << BTN_PIN);

    lcd_setup();
    lcd_cursr(0, 2);
    lcd_str("9-DIGIT COUNT");

    uint32_t countr = 0;
    show_countr(countr);

    while (1)
    {
        uint16_t duraton = get_btn_duraton();

        if (duraton > 0)
        {
            if (duraton >= 2000)
            {
                countr = 0;
            }
            else
            {
                countr++;
                if (countr > 999999999UL)
                {
                    countr = 0;
                }
            }
            show_countr(countr);
        }
    }

    return 0;
}
