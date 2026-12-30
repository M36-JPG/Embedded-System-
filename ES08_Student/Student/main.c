#include "drivers.h"

/* [Item 22] write your named constants here */

int main(void)
{
    /* variables: last distance, last temperature, mode, outputs */

    /* initialise UART, button, servo, ultrasonic (after servo), DHT22,
       fan and LED */

    while (1)
    {
        /* [Item 3, 4] check the button every 1 ms;
           toggle AUTO / MANUAL once per press */

        /* [Item 5, 6, 7] read the distance, correct it (- 1.5 cm),
           keep the last value if there is no echo */

        /* [Item 8, 9, 10] read the temperature (at least 2 s between reads),
           correct it (+ 1.5), failed read: keep the last value, LED on */

        /* [Item 17] keep the control logic in the correct order */

        /* [Item 13] temperature band: fan duty */

        /* [Item 14] louver angle of the band, and the door state */

        /* [Item 16] MANUAL mode */

        /* [Item 15] interlock: door open */

        /* [Item 18] drive the fan and the servo */

        /* [Item 24 - 30] print mode, distance and temperature on the terminal */
    }
}
