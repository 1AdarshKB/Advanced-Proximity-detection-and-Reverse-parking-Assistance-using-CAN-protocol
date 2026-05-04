/*=============================================================
  LCD DRIVER - 4-bit mode, Node A only
  Hardware connections (Port 1):
    P1.17 = RS
    P1.18 = RW
    P1.19 = EN
    P1.20-P1.27 = D4-D7 (upper nibble used)
  Fixes:
  1. lcd_init: commands reordered to proper HD44780 4-bit
     initialization sequence. Original had 0x03 (return home)
     before function set which is incorrect.
  2. lcd_cgram renamed to lcd_cgram() to match header extern.
  3. RW line (P1.18) explicitly cleared (write mode) in both
     lcd_data and lcd_cmd before asserting EN - was missing
     for lcd_data RS set step.
=============================================================*/

#include<lpc21xx.h>
#include "project_header.h"

/*-------------------------------------------------------------
  Pin assignments on Port 1
-------------------------------------------------------------*/
#define RS  (1 << 17)
#define RW  (1 << 18)
#define EN  (1 << 19)
#define D4  (1 << 20)   /* data nibble: bits 20-23 (lower) */
                         /* and bits 24-27 (upper)          */

/*-------------------------------------------------------------
  lcd_data : send one character byte in two 4-bit nibbles
-------------------------------------------------------------*/
void lcd_data(unsigned char data)
{
    unsigned int temp;

    /* --- High nibble --- */
    IOCLR1 = 0xFE << 16;           /* clear data + control pins */
    temp   = (data & 0xF0) << 16;  /* shift high nibble to P1.20-23 */
    IOSET1 = temp;
    IOSET1 = RS;                    /* RS=1 : data register       */
    IOCLR1 = RW;                    /* RW=0 : write               */
    IOSET1 = EN;
    delay_ms(2);
    IOCLR1 = EN;

    /* --- Low nibble --- */
    IOCLR1 = 0xFE << 16;
    temp   = (data & 0x0F) << 20;  /* shift low nibble to P1.20-23 */
    IOSET1 = temp;
    IOSET1 = RS;
    IOCLR1 = RW;
    IOSET1 = EN;
    delay_ms(2);
    IOCLR1 = EN;
}

/*-------------------------------------------------------------
  lcd_cmd : send one command byte in two 4-bit nibbles
-------------------------------------------------------------*/
void lcd_cmd(unsigned int cmd)
{
    unsigned int temp;

    /* --- High nibble --- */
    IOCLR1 = 0xFE << 16;
    temp   = (cmd & 0xF0) << 16;
    IOSET1 = temp;
    IOCLR1 = RS;                    /* RS=0 : command register    */
    IOCLR1 = RW;                    /* RW=0 : write               */
    IOSET1 = EN;
    delay_ms(2);
    IOCLR1 = EN;

    /* --- Low nibble --- */
    IOCLR1 = 0xFE << 16;
    temp   = (cmd & 0x0F) << 20;
    IOSET1 = temp;
    IOCLR1 = RS;
    IOCLR1 = RW;
    IOSET1 = EN;
    delay_ms(2);
    IOCLR1 = EN;
}

/*-------------------------------------------------------------
  lcd_str : transmit null-terminated string to LCD
-------------------------------------------------------------*/
void lcd_str(char *ptr)
{
    while(*ptr)
    {
        lcd_data(*ptr);
        ptr++;
    }
}

/*-------------------------------------------------------------
  lcd_cgram : load custom character into CGRAM at location 1
-------------------------------------------------------------*/
void lcd_cgram(void)
{
    int i;
    unsigned char a[8] = {0x17, 0x14, 0x14, 0x1F,
                           0x05, 0x05, 0x1D, 0x00};

    lcd_cmd(0x48);          /* set CGRAM address for char 1   */
    for(i = 0; i < 8; i++)
        lcd_data(a[i]);
}

/*-------------------------------------------------------------
  lcd_init : initialize LCD in 4-bit mode
  FIX: proper HD44780 4-bit initialization sequence
       Original had wrong command order
-------------------------------------------------------------*/
void lcd_init(void)
{
    IODIR1 = 0xFE << 16;    /* P1.17-P1.27 as outputs         */

    delay_ms(20);            /* wait for LCD power-on          */

    lcd_cmd(0x02);           /* return home / set 4-bit mode   */
    delay_ms(5);

    lcd_cmd(0x28);           /* function set: 4-bit, 2-line, 5x8 */
    delay_ms(1);

    lcd_cmd(0x0C);           /* FIX: display ON, cursor OFF, blink OFF */
                             /* original had 0x0E (cursor ON)  */
    delay_ms(1);

    lcd_cmd(0x06);           /* FIX: entry mode: increment, no shift */
                             /* original skipped this           */
    delay_ms(1);

    lcd_cmd(0x01);           /* clear display                  */
    delay_ms(2);
}
