#include<lpc21xx.h>
#include "typedef.h"
void tdelay_us(u32 n)
{
	T0MR0=n;  
	T0PR=15-1;	//pclk/15=15MHZ/15=MHZ
	T0TC=0;
	T0TCR=0X01;
	while(T0TC!=T0MR0);
}
void tdelay_ms(u32 n)
{
	T0MR0=n; 
	T0PR=15000-1;	//pclk/15=15MHZ/15=MHZ
	T0TC=0;
	T0TCR=0X01;
	while(T0TC!=T0MR0);
}
void tdelay_s(u32 n)
{
	T0MR0=n;   
	T0PR=15000000-1;	//pclk/15=15MHZ/15=MHZ
	T0TC=0;
	T0TCR=0X01;
	while(T0TC!=T0MR0);
}

