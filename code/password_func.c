#include<lpc21xx.h>
#include<string.h>
#include "typedef.h"
#include "defines.h"
#include "delay.h"
#include "lcd_func_defines.h"
#include "kpm_defines.h"
#include "i2c_defines.h"

#define I2C_EEPROM_SA 0x50
#define gLED 16 //P0.16
#define rLED 17 //P0.17

u8 p[5]="";
char ch;
u8 f=0;
u8 arr1[5]="1234";
u32 c=0,k1=3;
u8 str1[5]="";
u8 str2[5]="";

void touch_screen_start(void);
void i2c_password_write()
{
	i2c_eeprom_page_write(I2C_EEPROM_SA,0x00,arr1,4);
	delay_ms(1000);
	i2c_eeprom_seq_read(I2C_EEPROM_SA,0x00,p,4);
	delay_ms(1000);
	if(strcmp((const char *)arr1,(const char *)p)==0)
	{
		CPLBIT(IOPIN0,gLED);
		delay_s(2);														 
	}
	else
	{
		CPLBIT(IOPIN0,rLED);
		 delay_s(3);
	}	
}

void password_enter()
{
	u32 i,key1;
	SETBIT(IODIR0,gLED);
	SETBIT(IODIR0,rLED);
	if((ch=i2c_eeprom_read(I2C_EEPROM_SA,0x20))=='9')
	{
		i2c_eeprom_seq_read(I2C_EEPROM_SA,0x00,p,4);
	}
	else
	{
		 i2c_password_write();
	}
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

	if(strcmp((const char *)str1,(const char *)p)==0)
	{
		cmdLCD(clear_lcd);
		cmdLCD(goto_line1_pos0);
		strLCD(" LOGIN SUCCESS ");
		touch_screen_start();
	}
	else
	{
		cmdLCD(clear_lcd);
		cmdLCD(goto_line1_pos0);
		strLCD("LOGIN FAILED");
		cmdLCD(goto_line2_pos0);
		strLCD("YOU HAVE ");
		u32LCD(k1-c);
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

void i2c_password_create()
{ 
	i2c_eeprom_page_write(I2C_EEPROM_SA,0x20,str2,4);
	delay_ms(1000);
	i2c_eeprom_seq_read(I2C_EEPROM_SA,0x20,p,4);
	delay_ms(1000);
	if(strcmp((const char *)str2,(const char *)p)==0)
	{
		CPLBIT(IOPIN0,gLED);
		delay_s(2);	 														 
	}
	else											    
	{
		 CPLBIT(IOPIN0,rLED);
		delay_s(2);	
	}
	cmdLCD(clear_lcd);
	cmdLCD(goto_line1_pos0);
	strLCD("PASSWORD CREATED ");
	cmdLCD(goto_line2_pos0);
	strLCD("SUCCESSFULLY ");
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
