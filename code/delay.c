#include "delay.h"
#include "typedef.h"					  
void delay_s(u32 n)
{
	n=n*12000000;
	while(n--);
}
void delay_ms(u32 n)
{
	n=n*12000;
	while(n--);
}
void delay_us(u32 n)
{
	n=n*12;
	while(n--);
}

