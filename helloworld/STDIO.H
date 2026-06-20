#ifndef _STDIO_H
#define _STDIO_H

/*Data type typedefs*/
typedef unsigned char byte;
typedef unsigned short word;
typedef unsigned long dword;
typedef unsigned long long qword;

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned long uint32_t;
typedef unsigned long long uint64_t;

typedef signed char int8_t;
typedef signed short int16_t;
typedef signed long int32_t;
typedef signed long long int64_t;

#ifndef _size_t
#define _size_t
typedef unsigned size_t;
#endif

/*Structures*/
struct text_cursor {
	byte x;
	byte y;
	visible : 1;
};

/*Used for text colors and stuff*/
#ifndef _text_colors
#define _text_colors
enum text_colors {
	black,
	blue,
	green,
	cyan,
	red,
	magneta,
	brown,
	light_grey,
	dark_gray,
	light_blue,
	light_green,
	light_cyan,
	light_red,
	light_magneta,
	yellow,
	white
};
#endif

#define cr 0x0D
#define lf 0x0A
#define blink 128
#define text_screen_wide 80
#define text_screen_tall 25

#define com1 0x3f8
#define com2 0x2f8
#define com3 0x3e8
#define com4 0x2e8

/*Addresses and pointers*/
word far *text_address = (word far *)0xb8000000L;

struct text_cursor text_cur = { 0,0,1 };

/*Macro functions*/
#define print_char(a,b) text_address[text_cur.x+(text_cur.y<<6)+(text_cur.y<<4)] = (word)a+((word)b<<8),text_cur.x++
#define print_linear_char(a,b,c) text_address[c] = (word)a+((word)b<<8)
#define goto_xy(a,b) text_cur.x = a,text_cur.y = b

void print_text(char *string, byte color);
void clear_screen(void);

#include "stdio.c"

#endif