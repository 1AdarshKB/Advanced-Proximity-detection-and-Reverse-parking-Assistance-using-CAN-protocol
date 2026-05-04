/*=============================================================
  NODE A - CAN INTERRUPT
  Fix: flag declared volatile
=============================================================*/

#include<lpc21xx.h>
#include "project_header.h"

/* FIX: volatile - written in ISR, read in main loop */
extern volatile u32 flag;
extern CAN1 m1;

void can1_rx_handler(void) __irq
{
    m1.id  = C2RID;
    m1.dlc = (C2RFS >> 16) & 0xF;
    m1.rtr = (C2RFS >> 30) & 1;

    if(m1.rtr == 0)
    {
        m1.byteA = C2RDA;
        m1.byteB = C2RDB;
    }

    C2CMR  = (1 << 2);   /* release receive buffer */
    flag   = 1;
    VICVectAddr = 0;      /* acknowledge interrupt */
}

void en_can1_interupt(void)
{
    C2IER = 1;            /* enable receive interrupt */
}

void config_vic_for_can1(void)
{
    VICIntSelect      = 0;
    VICVectCntl2      = 27 | (1 << 5);
    VICVectAddr2      = (u32)can1_rx_handler;
    VICIntEnable      = (1 << 27);
}
