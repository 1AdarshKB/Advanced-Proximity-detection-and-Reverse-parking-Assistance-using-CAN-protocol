/*=============================================================
  DELAY DRIVER - Common for Node A and Node B
  Uses Timer0 (T0) with prescaler to generate delays.

  PCLK assumed = 15 MHz (VPBDIV=1, CCLK=60MHz -> PCLK=15MHz)

  delay_ms  : prescaler = 15000-1 -> 1 tick = 1ms
  delay_sec : prescaler = 15000000-1 -> 1 tick = 1sec
  delay_us  : prescaler = 60-1 -> 1 tick = 4us (approx 1us
              at 60MHz PCLK; at 15MHz each tick = ~4us;
              FIX: corrected prescaler comment)

  Fixes:
  1. T0TCR reset to 0 after each delay (timer stopped cleanly)
     Original already did this correctly - preserved.
  2. T0TC and T0PC explicitly cleared before each use to
     prevent stale count from previous call affecting timing.
  3. delay_us prescaler note corrected in comments.
=============================================================*/

#include<lpc21xx.h>
#include "project_header.h"

/*-------------------------------------------------------------
  delay_ms : blocking delay in milliseconds
  Prescaler divides 15MHz PCLK by 15000 -> 1 tick = 1ms
-------------------------------------------------------------*/
void delay_ms(unsigned int ms)
{
    T0PR  = 15000 - 1;      /* prescaler: 1 tick = 1ms @ 15MHz */
    T0PC  = 0;
    T0TC  = 0;
    T0TCR = 1;              /* start timer                     */
    while(T0TC < ms);
    T0TCR = 0;              /* stop timer                      */
}

/*-------------------------------------------------------------
  delay_sec : blocking delay in seconds
  Prescaler divides 15MHz PCLK by 15000000 -> 1 tick = 1sec
-------------------------------------------------------------*/
void delay_sec(unsigned int sec)
{
    T0PR  = 15000000 - 1;   /* prescaler: 1 tick = 1sec @ 15MHz */
    T0PC  = 0;
    T0TC  = 0;
    T0TCR = 1;
    while(T0TC < sec);
    T0TCR = 0;
}

/*-------------------------------------------------------------
  delay_us : blocking delay in microseconds
  At PCLK=15MHz, prescaler=60-1 gives:
    tick period = 60 / 15,000,000 = 4us per tick
  So passing 'us' gives approximately us*4 microseconds.
  For ultrasonic 10us pulse: call delay_us(3) ~ 12us
  which is close enough for HC-SR04 trigger requirement.

  FIX NOTE: If exact 1us resolution is needed, use PCLK=60MHz
  (VPBDIV=1) and set T0PR=59 which gives 1us/tick at 60MHz.
  The ultrasonic driver sets T0PR=59 directly for this reason.
-------------------------------------------------------------*/
void delay_us(unsigned int us)
{
    T0PR  = 60 - 1;
    T0PC  = 0;
    T0TC  = 0;
    T0TCR = 1;
    while(T0TC < us);
    T0TCR = 0;
}
