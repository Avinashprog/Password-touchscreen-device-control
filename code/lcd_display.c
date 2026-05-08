#include<LPC21XX.h>
#include "typedef.h"
#include "defines.h"
#include "delay.h"

#define lcd_d0 8	//p0.8 onwards
#define lcd_d1 9
#define lcd_d2 10
#define lcd_d3 11
#define lcd_d4 12
#define lcd_d5 13
#define lcd_d6 14
#define lcd_d7 15								
#define lcd_rs 16
#define lcd_rw 17
#define lcd_en 18

//hd44780 commmands
#define clear_lcd         0x01
#define ret_cur_home      0x02
#define shift_disp_right  0x06
#define shift_disp_leftf  0x07
#define disp_off          0x08
#define disp_on_cur_off   0x0c
#define disp_on_cur_on    0x0e
#define disp_on_cur_blk   0x0f
#define mode_8bit_1line   0x30
#define mode_4bit_1line   0x20
#define mode_8bit_2line   0x38
#define mode_4bit_2line   0x28
#define goto_line1_pos0   0x80
#define goto_line2_pos0   0xc0
#define goto_line3_pos0   0x94
#define goto_line4_pos0   0xd4
#define goto_cgram_start  0x40
#define shift_cur_left    0x10
#define shift_cur_right   0x14

u8 cgLUT[16]={0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E,0x00,0x1E,0x04,0x04,0x04,0x14,0x14,0x08,0x00};

void writeLCD(u8 data)
{
	SSETBIT(IOCLR0,lcd_rw);
	WRITEBYTE(IOPIN0,lcd_d0,data);
	SSETBIT(IOSET0,lcd_en);
	delay_us(1);
	SSETBIT(IOCLR0,lcd_en);
	delay_ms(2);
}
void cmdLCD(u8 cmd)
{
	SSETBIT(IOCLR0,lcd_rs);
	writeLCD(cmd);
}
void charLCD(u8 data)				                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
{
	SSETBIT(IOSET0,lcd_rs);
	writeLCD(data);
}                  
void init_LCD(void)
{
	WRITEBYTE(IODIR0,lcd_d0,0xff);
	SETBIT(IODIR0,lcd_rs);
	SETBIT(IODIR0,lcd_rw);
	SETBIT(IODIR0,lcd_en);
	delay_ms(15);
	cmdLCD(0x30);
	delay_ms(4);
	cmdLCD(0x30);
	delay_ms(4);
	cmdLCD(0x30);
	cmdLCD(mode_8bit_2line);
	cmdLCD(disp_on_cur_off);
	cmdLCD(clear_lcd);
	cmdLCD(shift_disp_right);
}      
void strLCD(s8 *p)
{
	while(*p!='\0')
		charLCD(*p++);
}                   
void u32LCD(u32 n)
{
	u8 a[10];
	s32 i=0;
	if(n==0)
	{
		charLCD('0');
	}
	else
	{
		while(n)
		{
			a[i++]=(n%10)+48;
			n/=10;
		}
		for(--i;i>=0;i--){
			charLCD(a[i]); 
			}
	}
}
void s32LCD(s32 n)
{
	if(n<0)
	{
		charLCD('-');
		n=-n;
	}
	u32LCD(n);
}
void timer_func(void);
void build_cg(u8 *p,u32 n);
/*
main()
{
	initLCD();
	cmdLCD(clear_lcd);
	cmdLCD(goto_line1_pos0);
	strLCD("hii   -");
	cmdLCD(goto_line2_pos0);
	strLCD("--");
	cmdLCD(clear_lcd);
	build_cg(cgLUT,16);
	while(1);
}
*/
/*
main()
{
	//u32 h=0,m=0,s=0;
	u32 i;
	initLCD();
	for(i=0;i<86400;i++)
	{
		timer_func();
	}
	while(1);
}  
*/ 
void build_cg(u8 *p,u32 n)
{
	u32 i;
	cmdLCD(goto_cgram_start);
	for(i=0;i<n;i++)
	{
		charLCD(p[i]);
	}
	cmdLCD(goto_line1_pos0);	
} 
void timer_func()
{
	static unsigned int h=0,m=0,s=0;
	cmdLCD(goto_line1_pos0);
	strLCD("     HH : MM : SS ");
	cmdLCD(goto_line2_pos0);
	if(h<24)
	{
		if(h<10)
		{
		  charLCD('0');
		}
		u32LCD(h);
		charLCD(':');
	}
	else
	{
		h=0;
	}
	if(m<60)
	{
		if(m<10)
		{
		  charLCD('0');
		}
		u32LCD(m);
		charLCD(':');
	}
	else
	{
		m=0;
		++h;
	}
	if(s<60)
	{
		if(s<10)
		{
		  	charLCD('0');
		}
		u32LCD(s);
		delay_s(1);
	}
	else
	{
		s=0;
		++m;
	}	
	s++;
	cmdLCD(clear_lcd);
}

/*
for(h=0;h<24;h++)
	{
		if(h<10)
		{
		  charLCD('0');
		}
		u32LCD(h);
		charLCD(':');
		for(m=0;m<60;m++)
		{
			if(m<10)
			{
		  		charLCD('0');
			}						 
			u32LCD(m);
			charLCD(':');
			for(s=0;s<60;s++)
			{
				if(h<10)
				{
		  			charLCD('0');
				}
				u32LCD(s);
				delay_s(1);
				cmdLCD(clear_lcd);
			}
		}
	}
*/ 
