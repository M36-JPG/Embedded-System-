#include "drivers.h"

#define TIMER1_PERIOD  40000u                  /* 20 ms in 0.5 us ticks */
#define TIMEOUT_TICKS  60000UL                 /* 30 ms */
#define TRIG_PULSE_US  10
#define TICKS_PER_CM   116u                    /* 58 us per cm, 2 ticks per us */

void ultrasonic_init(void)
{
    DDRC |= (1 << TRIG_PIN);
    DDRC &= (uint8_t)~(1 << ECHO_PIN);
    PORTC &= (uint8_t)~((1 << TRIG_PIN) | (1 << ECHO_PIN));
}

/* Given helper: ticks passed since *last; works across the Timer1 wrap */
static inline uint16_t ticks_since(uint16_t *last)
{
    uint16_t now = TCNT1;
    uint16_t d = (now >= *last) ? (uint16_t)(now - *last)
                                : (uint16_t)(TIMER1_PERIOD - *last + now);
    *last = now;
    return d;
}

/* ultrasonic_read: gives the raw distance in tenths of cm.
   Returns 0 if there is no echo, 1 if the reading is valid. */
uint8_t ultrasonic_read(uint16_t *raw_x10)
{
    uint32_t waited = 0, width = 0;
    uint16_t last;

    /* [Item 5] send the 10 us trigger and measure the echo width */
    if (PINC & (1 << ECHO_PIN)) { return 0; }  /* old echo still high */

    PORTC |= (1 << TRIG_PIN);
    _delay_us(TRIG_PULSE_US);
    PORTC &= (uint8_t)~(1 << TRIG_PIN);

    last = TCNT1;
    while (!(PINC & (1 << ECHO_PIN)))
    {
        waited += ticks_since(&last);
        if (waited > TIMEOUT_TICKS) { return 0; }
    }
    while (PINC & (1 << ECHO_PIN))
    {
        width += ticks_since(&last);
        if (width > TIMEOUT_TICKS) { return 0; }
    }
    width += ticks_since(&last);

    /* [Item 6] distance (cm) = echo width (us) / 58, in tenths, rounded */
    *raw_x10 = (uint16_t)((width * 10u + TICKS_PER_CM / 2u) / TICKS_PER_CM);
    return 1;
}

uint8_t Ultrasonic_ReadMedian(float *corrected_cm){
	float values[5] , temp;
	uint8_t i ,j;
	for(i= 0 ; i<5;i++){
		if(!ultrasonic_read(&values[i])) return 0; // any failed sample = fail 
		if(values[i] > 400.0f) return 0; // limit the read 
		_delay_ms(30); // to avoid repeated echoes 
	}
	// Sorting to take the median sample 
	for(i= 0; i < 5 ; i++){
		for(j = i+1 ; j < 5;j++){
			if(values[j] < values[i]){
				temp = values[i];
				values[i] = values[j];
				values[j] = temp; 
			}
		}
	}
	*corrected_cm = values[2] - 1.5f; ; //Calibration offset 
	if(*corrected_cm < 0) *corrected_cm = 0; // cannot be negative 
	return 1;
	
}

