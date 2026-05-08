#include<lpc21xx.h>
#include<string.h>
#include "typedef.h"
#include "defines.h"
#include "lcd_func_defines.h"
#define led1 19
int x=30,y=30,z=20;
int xt,yt,zt,j;
int cnt=0;
void InitUART0(void);
s8 cpybuff[23];
 u8 r_flag;
u8 k;
void touch_screen_start()
{
	SETBIT(IODIR0,led1);
    SETBIT(IOPIN0,led1);
	InitUART0();
	k=0;
	r_flag=0;
	while(r_flag == 0);
	for(j=2,xt=0;j<=5;j++)
	{
		xt=xt*10+(cpybuff[j]-48);
	}
	cmdLCD(clear_lcd);
	cmdLCD(goto_line1_pos0);
	u32LCD(xt);
	for(j=9,yt=0;j<=12;j++)
	{
		yt=yt*10+(cpybuff[j]-48);
	}
	cmdLCD(clear_lcd);
	cmdLCD(goto_line1_pos0);
	u32LCD(yt);
	for(j=16,zt=0;j<=19;j++)
	{
		zt=zt*10+(cpybuff[j]-48);
	}
	cmdLCD(clear_lcd);
	cmdLCD(goto_line1_pos0);
	u32LCD(zt);
	if(((xt>=20) && (xt<=45)) && ((yt>=20) && (yt<=45)) && ((zt>=10) && (zt<=35)))
	{
		cmdLCD(clear_lcd);
		cmdLCD(goto_line1_pos0);
  		strLCD("DOOR OPENS");
		cmdLCD(goto_line2_pos0);
		strLCD("successfully");
	}
	else
	{
		cmdLCD(clear_lcd);
		cmdLCD(goto_line1_pos0);
  		strLCD("DOORS NOT OPENED");
	}
	while(1);
}

