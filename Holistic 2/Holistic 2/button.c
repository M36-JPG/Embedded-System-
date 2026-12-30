#include "drivers.h"
#include <util/delay.h>
#define DEBOUNCE_MS 20u                         /* press must last this long */

static uint8_t manual = 0;
/* [Item 3] button_init: button pin as input with internal pull-up */
void button_init(void)
{
    /* write your code here */
	DDRD &= (1 << BUTTON_PIN);
	PORTD |= (1 << BUTTON_PIN);
	
}

/* [Item 3] button_poll_1ms: called every 1 ms. Returns 1 once when the
   button has been held for 20 ms, not again until it is released. */
uint8_t button_poll_1ms(void)
{
    /* write your code here */
	static uint8_t stable = 1 , count = 0;
	
	uint8_t now = (PIND & (1 << BUTTON_PIN)) ; // read the button state 
	
	if(stable = now ){
		count = 0; // nothing happened 
	}
	else if (++count >= DEBOUNCE_MS){
		stable = now ;    //change the state of the button 
		count = 0;
		if(stable == 0) return 1 ;
	}
	return 0;
	
	static uint16_t ms ; 
	while (ms--){
		if(button_poll_1ms()) manual != manual;
	}
	_delay_ms(1);
	
	
}
