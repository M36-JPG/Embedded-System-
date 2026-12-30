#include <avr/io.h>
#include "drivers.h"

/* [Item 22] write your named constants here */
static uint8_t fan = 0 , angle =0 ;
static int16_t temp = 0 ;
static float distance = 999;
static uint8_t manual = 0 , mode = 0, temp_ok , distance_ok;
static uint8_t i, index = 0, count = 0;
static float temp_corrected = 0;
static float temp_samples[4] = {0, 0, 0, 0};
void Led_Init (void){
	DDRD |= (1 << LED_PIN);
}
void Led_ON (void){
	PORTD |= (1 << LED_PIN);
}
void Led_OFF(void){
	PORTD &= ~(1 << LED_PIN);
}


int main(void)
{
    /* variables: last distance, last temperature, mode, outputs */
    uint8_t last_distance , last_temprature , door_state ;
	uint16_t ms = 0;
	
    /* initialize UART, button, servo, ultrasonic (after servo), DHT22,
       fan and LED */
	uart_init();
	button_init();
	servo_init();
	ultrasonic_init();
	dht_init();
	fan_init();
	Led_Init();
	

    while (1)
    {
        /* [Item 3, 4] check the button every 1 ms;
           toggle AUTO / MANUAL once per press */
         if(button_poll_1ms());
		  
        /* [Item 5, 6, 7] read the distance, correct it (- 1.5 cm),
           keep the last value if there is no echo */
		distance_ok = Ultrasonic_ReadMedian();
           if(distance_ok){
			   last_distance = distance;
		   }
		   else {
			   distance = last_distance;
		   }
        /* [Item 8, 9, 10] read the temperature (at least 2 s between reads),
           correct it (+ 1.5), failed read: keep the last value, LED on */
           temp_ok = dht_read(&temp);
		   if(ms >= 2000){
			  if(temp_ok){
				  temp_samples[index] = temp;
				  index = (index + 1) % 4;

				  if (count < 4)
				  count++;

				  uint8_t temp_sum = 0;
				  for (i = 0; i < count; i++)
				  temp_sum += temp_samples[i];

				  temp_corrected = (temp_sum / count) + 1.5f; // calibration
				  
				  last_temprature = temp_corrected;

				  Led_OFF();
			  }
			  else {
				  Led_ON();
			  } 
		   }
		   
		   else if (temp_ok)
		   {
			   if (mode < 1 && temp_corrected < 26)
			   mode = 1;

			   if (mode < 2 && temp_corrected >= 26 && temp_corrected < 30 )
			   mode = 2;

			   if (mode < 3 && temp_corrected >= 30)
			   mode = 3;
        /* [Item 17] keep the control logic in the correct order */

        /* [Item 13] temperature band: fan duty */
           if(mode == 1){
			   fan = 20;
		   }
		   else if (mode == 2){
				fan = 50;
			}
			else if (mode == 3){
				fan = 100;
			}
			
        /* [Item 14] louver angle of the band, and the door state */
         if(mode == 1){
				   angle = 30;
               }
			 else if (mode == 2){
				 angle = 60;
			 }  
			else if (mode == 3){
			  angle = 90;
			}
  door_state = 0;
			   
        /* [Item 16] MANUAL mode */
           if (manual){
	           fan = 60 , angle = 45;
           }
        /* [Item 15] interlock: door open */
           if (distance >= 20) { fan = 0; door_state = 1; } // to make the door open 
        /* [Item 18] drive the fan and the servo */
           servo_set(angle);
		   fan_set(fan);
        /* [Item 24 - 30] print mode, distance and temperature on the terminal */
    }
}
		   }
