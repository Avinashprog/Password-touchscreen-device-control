#include<LPC21XX.h>
#include "typedef.h"
#include "defines.h"

#define r0 16  //p0.16 onwards
#define r1 17
#define r2 18
#define r3 19
#define c0 20
#define c1 21
#define c2 22
#define c3 23
/*
#define r0 8  //p1.16 onwards
#define r1 9
#define r2 10
#define r3 11
#define c0 12
#define c1 13
#define c2 14
#define c3 15
*/
u8 kpm_lut[4][4]={'1','2','3','#','4','5','6','*','7','8','9','-','@','0','=','+'};
u8 code_lut[4]={14,13,11,7};
void init_kpm_pins()
{
	WRITENIBBLE(IODIR1,r0,15);
}
u8 col_scan()
{
	return READNIBBLE(IOPIN1,c0)<15?0:1;
}
u8 row_check()
{
	u8 rno;
	for(rno=0;rno<=3;rno++)
	{
		WRITENIBBLE(IOPIN1,r0,code_lut[rno]);
		if(!col_scan())
		{
			break;
		}
	}
	WRITENIBBLE(IOPIN1,r0,0);
	return rno;
}
u8 col_check()
{
	u8 cno;
	for(cno=0;cno<=3;cno++)
	{
		if(READNIBBLE(IOPIN1,c0)==code_lut[cno])
		{
			break;
		}
	}
	return cno;
}
u8 key_check()
{
	u8 keyv,rno,cno;
	while(col_scan());
	rno=row_check();
	cno=col_check();
	keyv=kpm_lut[rno][cno];
	return keyv;
}

