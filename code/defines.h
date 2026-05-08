#define SETBIT(word,bitpos) word|=(1<<bitpos)
#define SSETBIT(word,bitpos) word=1<<bitpos
#define CLRBIT(word,bitpos) word&=~(1<<bitpos)
#define SCLRBIT SSETBIT

#define CPLBIT(word,bitpos) word^=(1<<bitpos)
#define CPLNIBBLE(word,bitpos) word^=(15<<bitpos)
#define CPLBYTE(word,bitpos) word^=(0XFF<<bitpos)

#define WRITEBIT(word,bitpos,bit) word=(word&~(1<<bitpos))|(bit<<bitpos)
#define WRITENIBBLE(word,bitpos,bit) word=(word&~(15<<bitpos))|(bit<<bitpos)
#define WRITEBYTE(word,bitpos,bit) word=(word&~(0XFF<<bitpos))|(bit<<bitpos)

#define READBIT(word,bitpos) ((word>>bitpos)&1)
#define READNIBBLE(word,bitpos) ((word>>bitpos)&15)
#define READBYTE(word,bitpos) ((word>>bitpos)&0XFF)

#define READWRITEBIT(word,dbit,sbit) word=(word&~(1<<dbit))|(((word>>sbit)&1)<<dbit)
#define READWRITENIBBLE(word,dbit,sbit) word=(word&~(15<<dbit))|(((word>>sbit)&15)<<dbit)
#define READWRITEBYTE(word,dbit,sbit) word=(word&~(0XFF<<dbit))|(((word>>sbit)&0XFF)<<dbit)

#define READWRITEBIT2(sword,dword,dbit,sbit) dword=(dword&~(1<<dbit))|(((sword>>sbit)&1)<<dbit)
