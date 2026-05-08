#include<lpc21xx.h>
#include<string.h>
#include "typedef.h"
#include "defines.h"
#include "delay.h"
#include "lcd_func_defines.h"
#include "kpm_defines.h"
#include "i2c_defines.h"

#define I2C_EEPROM_SA 0x50
#define gLED 1<<16 //P0.16
#define rLED 1<<17 //P0.17

u8 p[5] __attribute__((at(0x40000040)))="";

u8 arr1[5]="1234";
u32 c=0,k=3;
u8 str1[5]="";
u8 str2[5]="4567";

void i2c_password_write(void);

void password_enter()
{
	u32 i,key1;
	IODIR0=gLED|rLED;
	/*		 
	i2c_eeprom_page_write(I2C_EEPROM_SA,0x00,arr1,4);
	delay_ms(1000);
	i2c_eeprom_seq_read(I2C_EEPROM_SA,0x00,p,4);
	delay_ms(1000);
	*/
	cmdLCD(clear_lcd);
	cmdLCD(goto_line1_pos0);
  	strLCD("ENTER PASSWORD");
	cmdLCD(goto_line2_pos0);
	for(i=0;i<4;i++)
	{
		delay_ms(100);
		key1=key_check();
		charLCD(key1);
		str1[i]=key1;
		while(!col_scan());
	}
	str1[4]='\0';
	if(strcmp((const char *)arr1,(const char *)p)==0)
	{
		IOPIN0^=gLED; 
		delay_s(2);														 
	}
	else
	{
		 IOPIN0^=rLED;
		 delay_s(3);
	}
	IOPIN0^=gLED;

	if(strcmp((const char *)str1,(const char *)p)==0)
	{
		cmdLCD(clear_lcd);
		cmdLCD(goto_line1_pos0);
		strLCD(" LOGIN SUCCESS ");
	}
	else
	{
		cmdLCD(clear_lcd);
		cmdLCD(goto_line1_pos0);
		strLCD("LOGIN FAILED");
		cmdLCD(goto_line2_pos0);
		strLCD("YOU HAVE ");
		u32LCD(k-c);
		strLCD(" CHANCES");
		delay_s(2);
		c++;
		if(c<3)
		{
			password_enter();
		}
		else
		{
			cmdLCD(clear_lcd);
			cmdLCD(goto_line1_pos0);
			strLCD("RESET PASSWORD");
			create_password();
			delay_s(2);
		}		
	}
}

void i2c_password_write()
{
	u32 j=0;
	
	//strcpy(str2,p);
	
	//IOPIN0^=rLED;
	IOPIN0^=gLED;
	cmdLCD(clear_lcd);
	cmdLCD(goto_line1_pos0);
	for(j=0;j<5;j++)
	{
		charLCD(p[j]);
	}
} 

void i2c_password_create()
{ 
	i2c_eeprom_page_write(I2C_EEPROM_SA,0x0020,str2,4);
	delay_ms(1000);
	i2c_eeprom_seq_read(I2C_EEPROM_SA,0x0020,p,4);
	delay_ms(1000);
	if(strcmp((const char *)str2,(const char *)p)==0)
	{
		IOPIN0^=gLED; 														 
	}
	else
	{
		 IOPIN0^=rLED;
	}
}
void create_password()
{
	u32 i,key1;
	cmdLCD(clear_lcd);
	cmdLCD(goto_line1_pos0);
	strLCD("CREATE PASSWORD");
	cmdLCD(goto_line2_pos0);
	for(i=0;i<4;i++)
	{
		delay_ms(100);
		key1=key_check();
		charLCD(key1);
		str2[i]=key1;
		while(!col_scan());
	}
	i2c_password_create();
}

/*
void my_strcpy(u8 *s1,u8 *s2)
{
	u32 i;
	for(i=0;i<5;i++)
	{
		s2[i]=s1[i];
	}
}
u32 my_strcmp(u8 *s1,u8 *s2)
{
	u32 i;
	for(i=0;i<5;i++)
	{
		if(s1[i]!=s2[i])
			return 0;
	}
	return 1;
}
*/

