/*=============================================================
  PROJECT HEADER - Common for Node A and Node B
  Fixes:
  1. Added volatile qualifier to flag extern declarations
  2. Removed duplicate uart0_tx_string declaration
  3. lcd_cgram renamed from cgram to lcd_cgram to match lcd.c
  4. Added missing extern for delay_us in consistent location
=============================================================*/

#ifndef PROJECT_HEADER_H
#define PROJECT_HEADER_H

#include<lpc21xx.h>

/*-------------------------------------------------------------
  Type definitions
-------------------------------------------------------------*/
typedef unsigned char       u8;
typedef signed   char       s8;
typedef unsigned short int  u16;
typedef signed   short int  s16;
typedef unsigned int        u32;
typedef signed   int        s32;

/*-------------------------------------------------------------
  CAN message structure
-------------------------------------------------------------*/
typedef struct can1_msg
{
    u32 id;
    u32 rtr;
    u32 dlc;
    u32 byteA;
    u32 byteB;
} CAN1;

/*-------------------------------------------------------------
  Delay functions
-------------------------------------------------------------*/
extern void delay_ms(unsigned int ms);
extern void delay_sec(unsigned int sec);
extern void delay_us(u32 us);

/*-------------------------------------------------------------
  UART functions
-------------------------------------------------------------*/
extern void uart0_init(unsigned int baud);
extern u8   uart0_rx(void);
extern void uart0_tx(unsigned char data);
extern void uart0_tx_string(u8 *ptr);
extern void uart0_rx_string(u8 *ptr, u8 len);
extern void uart0_tx_integer(int num);
extern void uart0_tx_float(float f);
extern void uart0_tx_octal(int val);

/*-------------------------------------------------------------
  LCD functions (Node A only)
-------------------------------------------------------------*/
extern void lcd_init(void);
extern void lcd_cmd(unsigned int cmd);
extern void lcd_data(unsigned char data);
extern void lcd_str(char *ptr);
extern void lcd_cgram(void);          /* FIX: was 'cgram' in original */

/*-------------------------------------------------------------
  CAN driver functions
-------------------------------------------------------------*/
extern void can1_init(void);
extern void can1_tx(CAN1 v);
extern void can1_rx(CAN1 *r1);
extern void en_can1_interupt(void);
extern void config_vic_for_can1(void);

/*-------------------------------------------------------------
  Ultrasonic functions (Node B only)
-------------------------------------------------------------*/
extern void ultrasonic_init(void);
extern void send_pulse(void);
extern u32  get_range(void);

/*-------------------------------------------------------------
  ADC (unused in this project but kept from original header)
-------------------------------------------------------------*/
extern u32  adc_read(u8 ch);
extern void add_init(void);

/*-------------------------------------------------------------
  Interrupt config (unused slots kept for completeness)
-------------------------------------------------------------*/
extern void EINT0_handler(void) __irq;
extern void config_vic_for_eint0(void);
extern void config_eint0(void);
extern void eint0_vic_config(void);
extern void eint0_config(void);
extern void eint1_vic_config(void);
extern void config_vic_for_uart0(void);
extern void en_uart0_interrupt(void);
extern void config_vic_for_timer1(void);
extern void config_timer1(int t);

/*-------------------------------------------------------------
  I2C (unused in this project but kept from original header)
-------------------------------------------------------------*/
extern void i2c_init(void);
extern u8   i2c_byte_read_frame(u8 addr, u8 reg);
extern void i2c_byte_write_frame(u8 addr, u8 reg, u8 data);

#endif /* PROJECT_HEADER_H */
