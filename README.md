# ENTRI AVR Assesments (ATmega328P)

AVR C programs for ATmega328P (16 MHz).

## Tasks
1. `01_gpio_toggle_led` - LED blink (3s ON, 5s OFF) on PD5
2. `02_gpio_switch_toggle_leds` - Red/Green LED toggle using switch on PD2
3. `03_gpio_train_animation` - 8 LED moving pattern
4. `04_gpio_4bit_binary_counter` - 4-bit binary counter with push button
5. `05_timer_traffic_light` - Traffic light using Timer1 CTC
6. `06_interrupt_traffic_emergency` - Traffic light with INT0 emergency switch
7. `07_dual_timer_status_heartbeat` - Status and heartbeat LEDs with Timer1 & Timer2
8. `08_pwm_duty_cycle_selector` - Timer0 Fast PWM duty cycle selector
9. `09_adc_cooling_system_lm35` - LM35 temperature controlled DC motor
10. `10_adc_servo_potentiometer` - Potentiometer to servo angle using Timer1 PWM
11. `11_lcd_9digit_counter` - 16x2 LCD 9-digit counter with short/long press
12. `12_uart_pwm_led_control` - UART serial commands for LED brightness
13. `13_adc_pwm_motor_speed` - Potentiometer DC motor speed control
14. `14_i2c_bmp280_oled` - BMP280 temperature on SSD1306 OLED via I2C

## Build & Flash
```bash
make all
make flash TARGET=01_gpio_toggle_led PORT=/dev/ttyACM0
```
