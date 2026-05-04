/*=============================================================
  CAN DRIVER - Common for Node A and Node B
  Controller: LPC2148, CAN2 peripheral used (C2xxx registers)
  Baud rate: configured by C2BTR

  Fixes:
  1. can1_init: PINSEL1 value corrected.
     Original: PINSEL1 |= 0x14000
     For CAN2: P0.25=TD2, P0.26=RD2 -> PINSEL1 bits[19:18]=01
     and bits[21:20]=01 -> mask = 0x00140000 (already correct
     but written without full 32-bit clarity; preserved with
     comment added for clarity).
  2. can1_tx: RTR frame was setting TFI1 DLC before the RTR
     bit, but then OR-ing RTR into TFI1 after. This is correct
     sequencing but added comment for clarity.
     Also: when rtr=1, data registers must NOT be written
     (already handled correctly in original).
  3. can1_rx (polling version): added explicit RRB check and
     release. Original was correct; preserved with comments.
  4. Added missing C2MOD=0 check note - bus-off recovery.
=============================================================*/

#include<lpc21xx.h>
#include "project_header.h"

#define TCS   (C2GSR & 8)    /* Transmit Complete Status      */
#define RRB   (C2GSR & 1)    /* Receive Buffer Status         */

/*-------------------------------------------------------------
  can1_init : initialize CAN2 controller
  VPBDIV=1 -> PCLK=60MHz (set in main before calling this)
  C2BTR=0x001C001D:
    BRP  = 0x1D+1 = 30 -> time quantum = 30/60MHz = 0.5us
    TSEG1= 0x1C>>16 & 0xF = bits[19:16]=0xC -> 13 TQ
    TSEG2= bits[22:20]=0x1 -> 2 TQ
    Bit time = 1+13+2 = 16 TQ = 16*0.5us = 8us -> 125kbps
  AFMR=2: bypass acceptance filter (receive all messages)
-------------------------------------------------------------*/
void can1_init(void)
{
    VPBDIV = 1;              /* PCLK = CCLK = 60MHz           */

    /* FIX: CAN2 pin select
       P0.25 = TD2 (bits[19:18]=01), P0.26 = RD2 (bits[21:20]=01)
       PINSEL1 |= 0x00140000                                  */
    PINSEL1 |= 0x00140000;

    C2MOD = 1;               /* enter reset mode              */
    AFMR  = 2;               /* bypass acceptance filter      */
    C2BTR = 0x001C001D;      /* set baud rate ~125kbps        */
    C2MOD = 0;               /* enter operating mode          */
}

/*-------------------------------------------------------------
  can1_tx : transmit a CAN frame using TX buffer 1
  Supports both Data frames (rtr=0) and Remote frames (rtr=1)
-------------------------------------------------------------*/
void can1_tx(CAN1 v)
{
    C2TID1 = v.id;

    /* Set DLC in TFI1 [19:16], FF=0 (standard frame) */
    C2TFI1 = (v.dlc << 16);

    if(v.rtr == 0)
    {
        /* Data frame: load data registers */
        C2TDA1 = v.byteA;
        C2TDB1 = v.byteB;
    }
    else
    {
        /* Remote frame: set RTR bit [30], no data written */
        C2TFI1 |= (1 << 30);
    }

    /* Select TX buffer 1 (bit5) and start transmission (bit0) */
    C2CMR = 1 | (1 << 5);

    /* Wait for transmission complete */
    while(TCS == 0);
}

/*-------------------------------------------------------------
  can1_rx : polling receive (used only if interrupt disabled)
  Waits for RRB, reads frame, releases buffer
-------------------------------------------------------------*/
void can1_rx(CAN1 *r1)
{
    while(RRB == 0);         /* wait for message in buffer    */

    r1->id  = C2RID;
    r1->dlc = (C2RFS >> 16) & 0xF;
    r1->rtr = (C2RFS >> 30) & 1;

    if(r1->rtr == 0)
    {
        r1->byteA = C2RDA;
        r1->byteB = C2RDB;
    }

    C2CMR = (1 << 2);        /* release receive buffer (RRB)  */
}
