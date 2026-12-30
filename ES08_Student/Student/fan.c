#include "drivers.h"

#define DUTY_MAX   100u
#define PWM_STEPS  256u

/* [Item 11] fan_init: fan pin as output, Timer0 fast PWM.
   16 MHz / 64 / 256 = 977 Hz */
void fan_init(void)
{
    /* write your code here */
}

/* [Item 11] fan_set: sets the fan duty cycle, 0 to 100 % */
void fan_set(uint8_t duty)
{
    /* write your code here */
    (void)duty;
}
