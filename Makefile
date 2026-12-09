MCU          = atmega328p
F_CPU        = 16000000UL
CC           = avr-gcc
OBJCOPY      = avr-objcopy
AVRDUDE      = avrdude
PROGRAMMER   = arduino
PORT         ?= /dev/ttyACM0
BAUD         = 115200

CFLAGS       = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=gnu99

ASSIGNMENTS  = \
	01_gpio_toggle_led \
	02_gpio_switch_toggle_leds \
	03_gpio_train_animation \
	04_gpio_4bit_binary_counter \
	05_timer_traffic_light \
	06_interrupt_traffic_emergency \
	07_dual_timer_status_heartbeat \
	08_pwm_duty_cycle_selector \
	09_adc_cooling_system_lm35 \
	10_adc_servo_potentiometer \
	11_lcd_9digit_counter \
	12_uart_pwm_led_control \
	13_adc_pwm_motor_speed \
	14_i2c_bmp280_oled

all: $(ASSIGNMENTS)

$(ASSIGNMENTS): %: %/main.hex

%/main.elf: %/main.c
	$(CC) $(CFLAGS) -o $@ $<

%/main.hex: %/main.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@
	@avr-size --format=avr --mcu=$(MCU) $<

clean:
	rm -f */*.elf */*.hex */*.o

flash:
ifndef TARGET
	$(error TARGET not set. Example: make flash TARGET=01_gpio_toggle_led)
endif
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -b $(BAUD) -U flash:w:$(TARGET)/main.hex:i

.PHONY: all clean flash $(ASSIGNMENTS)
