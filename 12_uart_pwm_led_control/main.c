#define F_CPU 16000000UL
#define BAUD 9600
#define UBRR_V ((F_CPU / (16UL * BAUD)) - 1)

#include <avr/io.h>
#include <util/delay.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#define LED_PWM PD6

void uart_setup(void)
{
    UBRR0H = (uint8_t)(UBRR_V >> 8);
    UBRR0L = (uint8_t)(UBRR_V);
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  // 8N1
}

void uart_tx(char ch)
{
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = ch;
}

void uart_str(const char *s)
{
    while (*s)
    {
        uart_tx(*s++);
    }
}

char uart_rx(void)
{
    while (!(UCSR0A & (1 << RXC0)));
    return (char)UDR0;
}

void read_lin(char *buf, uint8_t max_l)
{
    uint8_t indx = 0;
    while (1)
    {
        char ch = uart_rx();
        uart_tx(ch);

        if (ch == '\r' || ch == '\n')
        {
            buf[indx] = '\0';
            uart_str("\r\n");
            if (indx > 0)
            {
                break;
            }
            continue;
        }
        else if (ch == '\b' || ch == 0x7F)
        {
            if (indx > 0)
            {
                indx--;
                uart_str(" \b");
            }
        }
        else
        {
            if (indx < max_l - 1)
            {
                buf[indx++] = ch;
            }
        }
    }
}

void pwm_setup(void)
{
    DDRD |= (1 << LED_PWM);
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A = 0;
}

void set_brigtness(uint8_t perc)
{
    if (perc > 100)
    {
        perc = 100;
    }

    OCR0A = (uint8_t)(((uint16_t)perc * 255UL) / 100UL);
}

int main(void)
{
    uart_setup();
    pwm_setup();

    uart_str("\r\n--- ATmega328P LED Terminal Controller Ready ---\r\n");
    uart_str("Commands: 'ON', 'OFF', or '0'-'100'\r\n> ");

    char rx_buffr[32];
    char tx_msg[64];

    while (1)
    {
        read_lin(rx_buffr, sizeof(rx_buffr));

        char *cmd = rx_buffr;
        while (*cmd == ' ') cmd++;

        char uppr_cmd[32];
        uint8_t i = 0;
        for (; cmd[i] && i < sizeof(uppr_cmd) - 1; i++)
        {
            uppr_cmd[i] = (char)toupper((unsigned char)cmd[i]);
        }
        uppr_cmd[i] = '\0';

        if (strcmp(uppr_cmd, "ON") == 0)
        {
            set_brigtness(100);
            uart_str("LED is now ON\r\n");
        }
        else if (strcmp(uppr_cmd, "OFF") == 0)
        {
            set_brigtness(0);
            uart_str("LED is now OFF\r\n");
        }
        else
        {
            char *endp;
            long val = strtol(uppr_cmd, &endp, 10);

            if (endp != uppr_cmd && *endp == '\0' && val >= 0 && val <= 100)
            {
                set_brigtness((uint8_t)val);
                snprintf(tx_msg, sizeof(tx_msg), "Brightness set to %ld%%\r\n", val);
                uart_str(tx_msg);
            }
            else
            {
                uart_str("Invalid Command! Use ON, OFF, or 0-100.\r\n");
            }
        }

        uart_str("> ");
    }

    return 0;
}
