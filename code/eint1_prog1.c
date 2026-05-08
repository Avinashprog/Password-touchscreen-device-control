#include<lpc21xx.h>
#include "defines.h"
#include "typedef.h"
#define eint_led 18 //led connection p0.16

void create_password(void);
#define eint_pin 0x0000000C
#define eint_chno 14

void eint0_isr(void) __irq
{
	//create_password();
	SETBIT(IOPIN0,eint_led);//isr activity
	SCLRBIT(EXTINT,0);
}

void Enable_intr()
{
	SETBIT(IODIR0,eint_led);
	PINSEL0=PINSEL0|eint_pin;
	SSETBIT(VICIntSelect,eint_chno);
	SSETBIT(VICIntEnable,eint_chno);
	SCLRBIT(EXTINT,0);
	SSETBIT(EXTMODE,0);
	SSETBIT(EXTPOLAR,1);
}


