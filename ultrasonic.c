/*=============================================================
  NODE A - MAIN
  Fixes:
  1. Removed duplicate local 'sw' declaration (was shadowing global)
  2. Fixed IODIR0 - RG is input, only LED and BUZZER are outputs
  3. Fixed v2.rtr assignment from m1.rtr before checking it
  4. Declared flag as volatile (modified in ISR, read in main)
=============================================================*/

#include<lpc21xx.h>
#include "project_header.h"

#define RG      ((IOPIN0>>14)&1)
#define LED     (1<<17)
#define BUZZER  (1<<21)

CAN1 v1, v2, m1;

/* FIX 4: volatile because flag is written in ISR, read in main */
volatile u32 flag;

u32 sw = 0;          /* FIX 1: only ONE declaration of sw (global) */
u32 data_flag = 0;

int main()
{
    lcd_init();
    lcd_str("node-A");

    /* FIX 2: RG is INPUT - do not include it in IODIR0 output set */
    IODIR0 = LED | BUZZER;
    IOSET0 = LED;

    can1_init();
    uart0_init(9600);
    en_can1_interupt();
    config_vic_for_can1();

    v1.id  = 0x123;
    v1.dlc = 2;

    while(1)
    {
        if(RG == 0)
        {
            while(RG == 0);   /* wait for button release */
            sw ^= 1;

            if(sw)
            {
                /* Reverse gear ENABLED */
                IOCLR0 = LED;
                uart0_tx_string("Reverse gear Enabled...\r\n");
                data_flag = 0;
                v1.rtr = 1;
                can1_tx(v1);
                uart0_tx_string("remote frame is sent\r\n");
            }
            else
            {
                /* Reverse gear DISABLED */
                IOSET0 = LED;
                IOCLR0 = BUZZER;
                data_flag = 1;
                v1.rtr = 0;
                can1_tx(v1);
                uart0_tx_string("data frame is sent\r\n");
            }
        }

        if(data_flag)
            IOCLR0 = BUZZER;

        if(flag == 1)
        {
            flag = 0;

            /* FIX 3: copy rtr from received frame before checking it */
            v2.id  = m1.id;
            v2.dlc = m1.dlc;
            v2.rtr = m1.rtr;   /* <-- was missing, caused wrong rtr check */

            if(v2.rtr == 0)
            {
                v2.byteA = m1.byteA;
                uart0_tx_integer(v2.byteA);
                uart0_tx_string("cm\r\n");
            }

            /* Buzzer pattern based on distance (cm) */
            if(v2.byteA > 300 && v2.byteA < 400)
            {
                IOSET0 = BUZZER;
                delay_sec(1);
                IOCLR0 = BUZZER;
                delay_sec(1);
            }
            else if(v2.byteA > 200 && v2.byteA <= 300)
            {
                IOSET0 = BUZZER;
                delay_ms(500);
                IOCLR0 = BUZZER;
                delay_ms(500);
            }
            else if(v2.byteA > 100 && v2.byteA <= 200)
            {
                IOSET0 = BUZZER;
                delay_ms(250);
                IOCLR0 = BUZZER;
                delay_ms(250);
            }
            else if(v2.byteA > 31 && v2.byteA <= 100)
            {
                IOSET0 = BUZZER;
                delay_ms(150);
                IOCLR0 = BUZZER;
                delay_ms(150);
            }
            else if(v2.byteA >= 2 && v2.byteA <= 31)
            {
                IOSET0 = BUZZER;
            }
        }
    }
}
