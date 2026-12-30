#ifndef DRIVERS_H
#define DRIVERS_H
#include "pins.h"

void    uart_init(void);
void    uart_print(const char *s);
void    uart_print_tenths(int16_t v);          /* 245 -> "24.5" */

void    button_init(void);
uint8_t button_poll_1ms(void);                 /* 1 once per press */

void    ultrasonic_init(void);                 /* needs servo_init first */
uint8_t ultrasonic_read(uint16_t *raw_x10);    /* 0 = no echo */

void    dht_init(void);
uint8_t dht_read(int16_t *raw_x10);            /* 0 = failed read */

void    fan_init(void);
void    fan_set(uint8_t duty);                 /* 0..100 % */

void    servo_init(void);
void    servo_set(uint8_t angle);              /* 0..90 deg */
#endif
