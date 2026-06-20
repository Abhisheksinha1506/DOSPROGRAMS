#ifndef DFILE_H
#define DFILE_H
typedef unsigned char byte;
typedef unsigned short word;
typedef unsigned long dword;
typedef unsigned long long qword;

typedef struct mainDriveInfo {
	struct time 		mi_time;
	struct date 		mi_date;
	struct dfree 		mi_dfree[3];
	struct fatinfo 		mi_fatinfo[3];
	struct devhdr		mi_devhdr;
	/*Initialize as 0, do not change*/
	size_t current_drive;
}mainDriveInfo;

typedef struct mouseInfo {
	char buttons;
	size_t x;	/*Position in text mode*/
	size_t y;
	size_t rx;	/*Real positions*/
	size_t ry;
	char bLeft;
	char bRight;
	char bMiddle;
}mouseInfo;

typedef struct fileInfo {
	FILE *stream;
	char fileName[11];
	qword size;
}fileInfo;

typedef struct instance {
	struct box {
		size_t fx;
		size_t fy;
		size_t tx;
		size_t ty;
	}box;
	struct mouseStatus {
		clickLeft : 1;
		clickRight : 1;
		clickMiddle : 1;
		hover : 1;
	}mouseStatus;
	word hotKey;
}instance;

/*Default register union*/
union REGS in,out;
mouseInfo mouseDef;

/*Mouse suppoort*/
void _Cdecl initMouse(void);
void _Cdecl getMouse(mouseInfo *x);
void _Cdecl endMouse(void);

/*Draw GUI routines*/
void _Cdecl drawButton(byte cl,byte bg,byte pbg,byte x,byte y,const char* s, instance *tas);
char * _Cdecl drawInput(size_t x,size_t y,char wide);

/*Miscellaneous*/
void _Cdecl clearScreen(size_t fromX,size_t fromY,size_t toX,size_t toY,char c);

#include "DRAW.C"
#include "MOUSE.C"
#endif