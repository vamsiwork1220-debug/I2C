//TRANSMIT A DATA FROM MASTER (LPC1768) TO SLAVE memory EEPROM 256 BYTE 
#include<lpc17xx.h>
#include "lcd.h"
#include "lcdfunction.c"
void i2c_config(void);
void i2c_start(void);
void i2c_data(unsigned char d);
void i2c_stop(void);
void pll_96mhz(void);
unsigned char i2c_read(void);
unsigned char b;

int main(){
 pll_96mhz();//CPU 96MHz
 i2c_config();
 lcd_config();
 /*start|sla|RW|ACK|Data|ACK|data|ack...stop
 SLA->0xA0 --- 1010 000 0*/
 //Dummy Write Cycle
  i2c_start();
  i2c_data(0xA0);//SLA Transmission
  i2c_data(0x00);//as memory location address
  i2c_start();
  i2c_data(0xA1);//1010 000 1-> RW-1 Read Operation
 
  //Actual I2C Read Operation
  b=i2c_read();
  lcd_data(b);
  b=i2c_read();
  lcd_data(b);
  b=i2c_read();
  lcd_data(b);
  b=i2c_read();
  lcd_data(b);
  b=i2c_read();
  lcd_data(b);
  b=i2c_read();
  lcd_data(b);
  b=i2c_read();
  lcd_data(b);
  i2c_stop();
}
		


void i2c_data(unsigned char d){
LPC_I2C0->I2DAT=d ; //LOAD DATA TO DATA REG
while(!(LPC_I2C0->I2CONSET&(1<<3)));	   //check i2c flag set or not 
LPC_I2C0->I2CONCLR=(1<<3);	//if set ,clear int flag 
}

void i2c_stop(void){
LPC_I2C0->I2CONSET=(1<<6); //generation of stop bit 
}

void pll_96mhz(void)
{
	LPC_SC->SCS = (1<<4)|(1<<5);
	LPC_SC->PLL0CON = 0;//(o<<0)
	LPC_SC->PLL0FEED = 0xAA;
	LPC_SC->PLL0FEED = 0x55;
	while(!(LPC_SC->SCS&(1<<6)));
	LPC_SC->CLKSRCSEL =1;
	LPC_SC->PLL0CFG =0x00F;
		LPC_SC->PLL0CON=1;//(1<<0)
	LPC_SC->PLL0FEED = 0xAA;
	LPC_SC->PLL0FEED = 0x55;
	LPC_SC->CCLKCFG = 3;
	while(!(LPC_SC->PLL0STAT&(1<<26)));
	LPC_SC->PLL0CON = (1<<0)|(1<<1);
		LPC_SC->PLL0FEED = 0xAA;
	LPC_SC->PLL0FEED = 0x55;
}
unsigned char i2c_read(void)
{
  unsigned char read;
  while(!(LPC_I2C0->I2CONSET&(1<<3)));//check I2C Flag set or not
  LPC_I2C0->I2CONCLR=(1<<3);//If set, clear int flag
  read = LPC_I2C0->I2DAT;//Read the data from I2C
  return read;
}