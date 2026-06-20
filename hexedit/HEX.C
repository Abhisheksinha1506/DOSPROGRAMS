#include <stdio.h>
#include <stdlib.h>
#include <dos.h>

/*
Program name	: Hex Editor
Compiled with	: TurboC
Author		: SuperLeaf 1995
Date		: 9/13/2019
DOS Version	: MS DOS 6.22
*/

struct REGPACK reg;
unsigned char *file;
FILE *fIn,fOut;
size_t fs;
char input;
size_t i;
unsigned long long offset = 0;

size_t filesize(FILE *stream) {
	register size_t areg;
	areg = 0;
	while(fgetc(stream) != EOF) {
		areg++;
	}
	fseek(stream,SEEK_SET,0);
	return areg;
}

int main(int argc, char *argv[]) {
	if(argc != 2) {
		printf("Usage: [program name] [file]\n");
		return 1;
	}
	file = (unsigned char *)malloc(4096);
	if(file == NULL) {
		printf("Not engough memory\n");
		return 2;
	}
	/*Initialize MOUSE.COM*/
	reg.r_ax = 0;
	reg.r_bx = 0;
	intr(0x33,&reg);
	reg.r_ax = 1;
	intr(0x33,&reg);
	fIn = fopen(argv[1],"r+b");
	if(!fIn) {
		free(file);
		printf("Can't open file\n");
		return 3;
	}
	/*Get file size*/
	fs = filesize(fIn);
	/*Clear input*/
	input = 0x0;
	/*Clear screen*/
	clrscr();
	/*Default colour*/
	textcolor(0xB);
	textbackground(0x1);
	/*Paint the screen part 2: electric boogaloo*/
	for(i = 0; i < 80*25; i++) {
		cprintf(" ");
	}
	/*Highlight shit, lets swap 'em!*/
	textcolor(0x1);
	textbackground(0xB);
	gotoxy(2,1);
	cprintf("HexEditor");
	gotoxy(14,1);
	cprintf("%s",argv[1]);
	gotoxy(26,1);
	cprintf("%u bytes",fs);
	/*We set back the normal coolours of our program, damn it!*/
	textcolor(0xB);
	textbackground(0x1);
	while(input != 0x1B) {
		retry:
		if(offset<<4 > fs) {
			offset--;
			goto retry;
		}
		for(i = 0; i < offset<<4; i++) {
			fread((char *)0x0000EFFF,sizeof(unsigned char),1,fIn);
		}
		fread(file,sizeof(unsigned char),256,fIn);
		/*Display current offset*/
		for(i = 0; i < 16; i++) {
			gotoxy(3,2+i);
			cprintf("%X: ",i+offset);
		}
		for(i = 0; i < 256; i++) {
			gotoxy(7+((i&15)*3),2+(i/16));
			cprintf("%X ",file[i]);
			gotoxy(64+(i&15),2+(i/16));
			cprintf("%c",file[i]);
		}
		/*Display the HEX thing*/
		noUpdate:
		input = getch();
		switch(input) {
			case 'w':
				offset--;
				break;
			case 's':
				offset++;
				break;
			case 0x1B:
				break;
			default:
				goto noUpdate;
		}
	}
	return 0;
}