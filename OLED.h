#ifndef _OLED_H
#define _OLED_H

#include <REGX52.H>
#include <INTRINS.h>
#include "oledfont.h"
 
#define MAX_COLUMN	128
#define MAX_ROW		64
 
sbit SCL = P1^3;
sbit SDA = P1^4;
 
void Delay6us()
{
    _nop_();
}
 
void IIC_start()
{
    SDA = 1;
    SCL = 1;
    Delay6us();
    SDA = 0;
    Delay6us();
    SCL = 0;
}
 
void IIC_stop()
{
    SDA = 0;
    SCL = 1;
    Delay6us();
    SDA = 1;
    Delay6us();
}
 
char IIC_ACK()
{
    char flag;
    SDA = 1;
    Delay6us();
    SCL = 1;
    Delay6us();
    flag = SDA;
    Delay6us();
    SCL = 0;
    Delay6us();
 
    return flag;
}
 
void IIC_send_byte(char send_data)
{
    int i;
 
    for(i=0;i<8;i++)
    {
        SCL = 0;
        SDA = send_data & 0x80;
        Delay6us();
        SCL = 1;
        Delay6us();
        SCL = 0;
        Delay6us();
        send_data <<= 1;
    }
}
 
void oled_cmd(char cmd)
{
    IIC_start();
    IIC_send_byte(0x78);
    IIC_ACK();
    IIC_send_byte(0x00);
    IIC_ACK();
    IIC_send_byte(cmd);
    IIC_ACK();
    IIC_stop();
}
 
void oled_data(char Data)
{
    IIC_start();
    IIC_send_byte(0x78);
    IIC_ACK();
    IIC_send_byte(0x40);
    IIC_ACK();
    IIC_send_byte(Data);
    IIC_ACK();
    IIC_stop();
}
 
void oled_clear()       
{
    unsigned char i,j;
    for(i=0;i<8;i++)        
    {
        oled_cmd(0xB0+i);
        oled_cmd(0x00);         
        oled_cmd(0x10);
        for(j=0;j<128;j++)  
        {
            oled_data(0);   
        }
    }
}
 
void oled_setpos(unsigned char x, unsigned char y) 
{
    oled_cmd(0xB0+y);
	  oled_cmd((x&0xF0) >> 4 | 0x10);
	  oled_cmd((x&0x0F));
}
 
void oled_showchar(unsigned int x,unsigned int y, char ch, unsigned int c_size)
{
	unsigned char c=0,i=0;
	c = ch - ' ';
	if (x>MAX_COLUMN-1) {
	   x = 0;
	   y = y+2;
	}
	if(c_size ==16) {
			oled_setpos(x,y);	
			for(i=0;i<8;i++)
			  oled_data(F8X16[c*16+i]);
			oled_setpos(x,y+1);
			for(i=0;i<8;i++)
			  oled_data(F8X16[c*16+i+8]);
	} else {	
				oled_setpos(x,y);
				for(i=0;i<6;i++)
				oled_data(F6x8[c][i]);	
	}
}
 
void oled_showstring(unsigned char x, unsigned char y, char *str, unsigned int c_size) 
{
	unsigned char j=0;
	while (str[j]!='\0') {
	  oled_showchar(x,y,str[j],c_size);
		x+=8;
		if (x>120) {
		   x = 0;
			 y+=2;
		}
		j++;
	}
}
 
 
void oled_init()
{
    oled_cmd(0xAE);
    oled_cmd(0x00);
    oled_cmd(0x10);
    oled_cmd(0x40);
    oled_cmd(0xB0);
    oled_cmd(0x81);
    oled_cmd(0xFF);
    oled_cmd(0xA1);
    oled_cmd(0xA6);
    oled_cmd(0xA8);
    oled_cmd(0x3F);
    oled_cmd(0xC8);
    oled_cmd(0xD3);
    oled_cmd(0x00);
    oled_cmd(0xD5);
    oled_cmd(0x80);
    oled_cmd(0xD9);
    oled_cmd(0xF1);
    oled_cmd(0xDA);
    oled_cmd(0x12);
    oled_cmd(0xDB);
    oled_cmd(0x30);
    oled_cmd(0x8D);
    oled_cmd(0x14);
    oled_cmd(0xAF);
}

#endif