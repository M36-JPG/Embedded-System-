#include "drivers.h"

#define SERVO_TOP    39999u                    /* 20 ms = 50 Hz */
#define PULSE_0DEG   2000u                     /* 1.0 ms */
#define PULSE_SPAN   1000u                     /* +0.5 ms at 90 deg */
#define ANGLE_MAX    90u

/* [Item 12] servo_init: 50 Hz servo signal on OC1A, starting at 0 deg */
void servo_init(void)
{   
    /* Given: Timer1 fast PWM, TOP = ICR1, /8 (also used by the ultrasonic) */
    ICR1   = SERVO_TOP;
    TCCR1A = (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);
    /* write your code here */
	DDRB |= (1<< SERVO_PIN);
	OCR1A = PULSE_0DEG;
}

/* [Item 12] servo_set: moves the louver, angle limited to 0..90 deg */
void servo_set(uint8_t angle)
{
    /* write your code here */
	uint16_t pulse ;
	if(angle > ANGLE_MAX) angle = ANGLE_MAX;
	pulse = PULSE_0DEG + (uint16_t)((uint32_t)angle * PULSE_SPAN / ANGLE_MAX); //32 bit bec 90*1000 does not fit in 16 bit
	OCR1A = pulse ;
    (void)angle;
}
