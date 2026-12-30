#ifndef PINS_H
#define PINS_H
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#define BUTTON_PIN  PD2     /* to GND, pull-up            */
#define LED_PIN     PD4     /* failed-read LED            */
#define FAN_PIN     PD6     /* OC0A -> fan driver         */
#define DHT_PIN     PD7     /* DHT22 data                 */
#define SERVO_PIN   PB1     /* OC1A -> servo signal       */
#define TRIG_PIN    PC0
#define ECHO_PIN    PC1
#endif
