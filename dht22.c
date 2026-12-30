#include "drivers.h"

#define START_MS     18                        /* Proteus model needs 18 ms */
#define TIMEOUT_T    200u                      /* 100 us in 0.5 us ticks */
#define ONE_LIMIT_T  90u                       /* high > 45 us is a 1 */

/* Timer2 at F_CPU/8: one tick = 0.5 us */
void dht_init(void)
{
    TCCR2A = 0;
    TCCR2B = (1 << CS21);
    DDRD  &= (uint8_t)~(1 << DHT_PIN);
    PORTD |= (1 << DHT_PIN);
}

/* Given helper: wait while the line stays at 'level'.
   Returns ticks, or 0 on timeout */
static uint8_t wait_while(uint8_t level)
{
    TCNT2 = 0;
    while (((PIND >> DHT_PIN) & 1u) == level)
    {
        if (TCNT2 > TIMEOUT_T) { return 0; }
    }
    return (uint8_t)(TCNT2 + 1u);
}

/* dht_read: gives the raw temperature in tenths of degC.
   Returns 0 on a failed read, 1 if the reading is valid. */
uint8_t dht_read(int16_t *raw_x10)
{
    /* Given: start pulse and sensor response */
    PORTD &= (uint8_t)~(1 << DHT_PIN);
    DDRD  |= (1 << DHT_PIN);
    _delay_ms(START_MS);
    DDRD  &= (uint8_t)~(1 << DHT_PIN);         /* release */
    PORTD |= (1 << DHT_PIN);
    _delay_us(5);

    if (!wait_while(1)) { return 0; }
    if (!wait_while(0)) { return 0; }
    if (!wait_while(1)) { return 0; }

    /* [Item 8] read 40 bits, check the checksum, get the temperature */
    uint8_t data[5] = {0};
    uint8_t i, high;
    int16_t t;

    for (i = 0; i < 40; i++)
    {
        if (!wait_while(0)) { return 0; }
        high = wait_while(1);
        if (!high) { return 0; }
        data[i / 8] = (uint8_t)(data[i / 8] << 1);
        if (high > ONE_LIMIT_T) { data[i / 8] |= 1u; }
    }
    if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4]) { return 0; }

    t = (int16_t)(((uint16_t)(data[2] & 0x7Fu) << 8) | data[3]);
    *raw_x10 = (data[2] & 0x80u) ? (int16_t)-t : t;
    return 1;
}
