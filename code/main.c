#include<lpc21xx.h>
#include "lcd_func_defines.h"
#include "kpm_defines.h"
#include "i2c_defines.h"

int main()
{
    init_kpm_pins();
    init_LCD();
	lcd_start();
	init_i2c();
	//Enable_intr();
	password_enter();
	while(1);
}
