#include "typedef.h"
//hd44780 commands
#define clear_lcd         0x01
#define ret_cur_home      0x02
#define shift_disp_right  0x06
#define shift_disp_left   0x07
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

void Scroll_func(void);
void lcd_start(void);
void writeLCD(u8 data);
void cmdLCD(u8 cmd);
void charLCD(u8 data);
void init_LCD(void);
void strLCD(u8 *p);
void u32LCD(u32 n);
void s32LCD(s32 n);



