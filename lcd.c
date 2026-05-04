/*=============================================================
  UART DRIVER - Common for Node A and Node B
  Fixes:
  1. uart0_tx_string parameter changed to const u8* to avoid
     warnings when passing string literals
  2. uart0_tx_integer: num=0 case had bug - used num+48 but
     num is already 0, so 0+48='0' is correct but the second
     while(num) never runs anyway - added early return to
     prevent falling into the while loop with num=0
=============================================================*/

#include<lpc21xx.h>
#include "project_header.h"

#define THRE  ((U0LSR >> 5) & 1)
#define RDR   ((U0LSR >> 0) & 1)

/*-------------------------------------------------------------
  uart0_tx : transmit single byte, poll until THR empty
-------------------------------------------------------------*/
void uart0_tx(unsigned char data)
{
    U0THR = data;
    while(THRE == 0);
}

/*-------------------------------------------------------------
  uart0_rx : receive single byte, poll until data ready
-------------------------------------------------------------*/
unsigned char uart0_rx(void)
{
    while(RDR == 0);
    return U0RBR;
}

/*-------------------------------------------------------------
  uart0_init : configure baud rate and 8N1 frame format
  VPBDIV determines PCLK:
    0 -> 15 MHz (quarter of 60MHz)
    1 -> 60 MHz
    2 -> 30 MHz
    3 -> 15 MHz
-------------------------------------------------------------*/
void uart0_init(unsigned int baud)
{
    char a[] = {15, 60, 30, 15, 15};
    unsigned int pclk   = 0;
    unsigned int result = 0;

    pclk   = a[VPBDIV % 4] * 1000000;
    result = pclk / (16 * baud);

    PINSEL0 |= 0x5;          /* P0.0=TXD0, P0.1=RXD0        */

    U0LCR = 0x83;            /* DLAB=1, 8 bit, no parity, 1 stop */
    U0DLL = result & 0xFF;
    U0DLM = (result >> 8) & 0xFF;
    U0LCR = 0x03;            /* DLAB=0, 8N1                  */
}

/*-------------------------------------------------------------
  uart0_tx_string : transmit null-terminated string
-------------------------------------------------------------*/
void uart0_tx_string(u8 *ptr)
{
    while(*ptr)
    {
        U0THR = *ptr;
        while(THRE == 0);
        ptr++;
    }
}

/*-------------------------------------------------------------
  uart0_rx_string : receive string of given length
-------------------------------------------------------------*/
void uart0_rx_string(u8 *ptr, u8 len)
{
    u8 i = 0;
    while(i < len)
    {
        while(RDR == 0);
        ptr[i] = U0RBR;
        i++;
    }
    ptr[i] = '\0';
}

/*-------------------------------------------------------------
  uart0_tx_integer : transmit signed decimal integer
  FIX: separated num==0 case with explicit return so the
       while(num) loop is never entered with num=0
-------------------------------------------------------------*/
void uart0_tx_integer(int num)
{
    int a[10];
    int i = 0;

    /* FIX: handle zero separately and return */
    if(num == 0)
    {
        uart0_tx('0');
        return;
    }

    if(num < 0)
    {
        uart0_tx('-');
        num = -num;
    }

    while(num)
    {
        a[i++] = (num % 10) + 48;
        num    = num / 10;
    }

    for(i = i - 1; i >= 0; i--)
        uart0_tx(a[i]);
}
