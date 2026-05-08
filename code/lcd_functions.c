#include<LPC21XX.h>
#include<string.h>
#include "typedef.h"
#include "defines.h"
#include "delay.h"
#include "lcd_func_defines.h"

//lcd pin connections
#define lcd_d0 5  //p1.16  onwards
/*
#define lcd_d1 17
#define lcd_d2 18
#define lcd_d3 19
#define lcd_d4 20
#define lcd_d5 21
#define lcd_d6 22
#define lcd_d7 23
*/
#define lcd_rw 13

#define lcd_rs 14
#define lcd_en 15

void lcd_start()
{
	cmdLCD(clear_lcd);
  	cmdLCD(goto_line1_pos0);
  	strLCD(" WELCOME TO THE ");
	cmdLCD(goto_line2_pos0);
	strLCD(" PROJECT ");
	delay_s(1);
}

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
	cmdLCD(disp_on_cur_on);
	cmdLCD(clear_lcd);
	cmdLCD(shift_disp_right);
}

void strLCD(u8 *p)
{
	while(*p)
	{
		charLCD(*p++);
	}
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
		for(--i;i>=0;i--)
		{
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
/*
void f32LCD(f32 n,u32 nDP)
{
	s32 t,i;
	if(n<0.0)
	{
		n=-n;
		charLCD('-');
	}
	t=n;
	u32LCD(t);
	charLCD('.');
	for(i=0;i<nDP;i++)
	{
		n=(n-t)*10;
		t=n;
		charLCD(t+48);
	}
}
void binLCD(u32 n,u32 nBD)
{
	s32 i;
	for(i=(nBD-1);i>=0;i--)
	{
		charLCD(((n>>i)&1)+48);
	}
}
*/
/*
s8 scrollText[] = "Scrolling Text ";
u32 scrollPosition=0;
s32 textLength=14;
//s32 textLength=strlen(scrollText);
void Scroll_func(void) {
  while (1) {
		u32 i,j;
    for (i = 0; i <16; i++) {
      cmdLCD(clear_lcd);
      cmdLCD(goto_line2_pos0);
      for (j = i; j < i +16; j++) {
        charLCD(scrollText[(j + scrollPosition) % textLength]);
      }
      delay_ms(50); // Adjust the scrolling speed
    }
    scrollPosition = (scrollPosition + 1) % textLength;
  }
}

void string_rotation(s8 *p1,u32 n)
{
	u32 i,j,k;
	s8 ch;
	for(k=0;p1[k];k++);
	for(j=0;j<n;j++)
	{
		ch=p1[k-1];
		for(i=k-1;i>0;i--)
		{
			p1[i]=p1[i-1];
		}
		p1[0]=ch;
		cmdLCD(clear_lcd);
		strLCD(p1);
		delay_us(100);
	}
}

void hexLCD(u32 n)
{
	u8 a[8],t;
	s32 i=0;
	if(n==0)
	{
		strLCD("00000000");
	}
	else
	{
		while(n)
		{
			t=n%16;
			t=t>9?((t-10)+'A'):(t+48);
			a[i++]=t;
			n/=16;
		}
		for(--i;i>=0;i--)
		{
			charLCD(a[i]);
		}
	}
}
*/
/*
void BuildCGRAM(s8 *p,u32 nbytes)
{
	u32 i;
	cmdLCD(goto_cgram_start);
	for(i=0;i<nbytes;i++)
	{
		charLCD(p[i]);
	}
	cmdLCD(goto_line1_pos0);
}
void flash_sentence(s8 *p)
{
	u8 i;
	for(i=0;i<5;i++)
	{
		cmdLCD(goto_line2_pos0);
		strLCD("          ");
		delay_us(50);
		cmdLCD(goto_line2_pos0);
		strLCD(p);
		delay_us(50);
	}
}

void sw_press_count(void)
{
	u8 c=0,k;
	k=c+48;
	CLRBIT(IODIR1,sw1);  //making input pin
	strLCD("Switch count:");
	cmdLCD(goto_line2_pos0);
	charLCD(k);
	while(1){
		while((IOPIN1 & sw1))
		{
			c++;
			cmdLCD(0XC0);
			k=c+48;
			charLCD(k);
			delay_us(10);
		}
	}
}
*/


