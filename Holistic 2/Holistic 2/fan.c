#include "drivers.h"

#define DUTY_MAX   100u
#define PWM_STEPS  256u

/* [Item 11] fan_init: fan pin as output, Timer0 fast PWM.
   16 MHz / 64 / 256 = 977 Hz */
void fan_init(void)
{
    /* write your code here */
	DDRD |= (1 << FAN_PIN);
	TCCR0A = (1 << COM0A1)|(1 << WGM01)|(1 << WGM00); // fast PWM , Prescaler 64 , 
	TCCR0B = (1 << CS00) | (1 << CS01);
	OCR0A = 0; 
}

/* [Item 11] fan_set: sets the fan duty cycle, 0 to 100 % */
void fan_set(uint8_t duty)
{
    /* write your code here */
	if (duty > 100) duty =100; // limit the duty 0 to 100 
	OCR0A = (uint16_t) duty*255/100; // convert from 0 to 100 , to be  0 to 255 
    (void)duty;
}
