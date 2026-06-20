#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

/*SLAMJACK IDE*/

typedef unsigned char byte;
typedef unsigned short word;
typedef unsigned long dword;
typedef unsigned long long qword;

static word maxBufLen = 32000; /*Avoid UB*/
static word maxLines = 	32000; /*If higher than max lines, then we have prob*/

void color(byte b,byte f) {
	textcolor(b);
	textbackground(f);
	return;
}

int main(void) {
	register word a; /*Current position (of cursor) in buffer*/
	register word b; /*Max buffer lenght (last character position)*/
	static word c; /*Used to restore b*/
	register word d; /*Line no.*/
	register word e; /*Char no.*/
	static word f; /*Used as a flag for overflows*/
	static word g; /*Flag 2 for not printing arrow keys*/

	register word x; /*Self explaining*/
	register word y;

	register word i; /*Important iterator o_o*/

	static byte input;

	FILE *fp;

	byte *buffer;

	clrscr(); /*Clear screen to leave no traces of console*/

	buffer = (byte *)malloc(32000);
	if(buffer == NULL) {
		return -1;
	}

	input = 0;
	a = 0; /*Current position in buffer*/
	b = 0;
	buffer[0] = '\0'; /*Avoid weird stuff*/

	/*Default color*/
	color(0x1,0xB);

	f = 0;
	x = 0;
	y = 0;
	d = 0;

	/*Print last line no.*/
	/*color(0x0,0xB);
	gotoxy(1,2+d);
	cprintf("%6u",d);*/
	color(0x0,0xF);
	/*Top bar*/
	color(0xF,0x1);
	gotoxy(1,1);
	for(i = 0; i < 80; i++) {
		cprintf(" ");
	}
	gotoxy(1,1);
	cprintf("SLAMJACK SUITE - EDITOR V1.0");

	while(input != 0x1B) {
		input = getch();
		switch(input) {
			case 0:
				input = getch();
				switch(input) {
					case 0x48:
						y--;
						g = 1;
						break;
					case 0x50:
						y++;
						g = 1;
						break;
					case 0x4B:
						x--;
						a-=2;
						g = 1;
						break;
					case 0x4D:
						x++;
						a-=2;
						g = 1;
						break;
					case 0x1B:
						g = 1;
						break;
					default:
						break;
				}
		}
		if(y > maxLines) {
			y = 0;
		}
		if(x > 70) {
			x = 0;
		}
		if(g != 1) {
			if(a != b) {
				/*Swap all characters for n+1*/
				for(i = b; i > a; i--) {
					buffer[i+1] = buffer[i];
				}
				buffer[i] = input;
			} else {
				buffer[a] = input;
			}
		}
		if(g == 1) {
			g = 0;
		}
		if(buffer[a] == 0x8) {
			c = b; /*If we overflow (see below), restore B*/
			if(a != b) {
				/*Swap all to remove this char*/
				for(i = a; i < b; i++) {
					buffer[i] = buffer[i+1];
				}
				a -= 2;
				b -= 2;
			} else {
				buffer[a] = 0;
				a -= 2;
				b -= 2;
			}
		}
		if(a > maxBufLen) {
			a = 0;
			f = 1;
		}
		if(b > maxBufLen) {
			b = c;
			f = 1;
		}
		buffer[b+1] = '\0';
		/*Paint some screen of blue*/
		color(0xF,0x0);
		gotoxy(1,2);
		for(i = 0; i < 23*80; i++) {
			cprintf(" ");
		}
		/*Print buffer*/
		color(0x0,0xF);
		d = 0; e = 0; i = 0;
		/*Skip lines if y > 0*/
		while(d != y) {
			switch(buffer[i]) {
				case 0xD:
					d++;
					break;
				default:
					break;
			}
			i++;
		}
		d = 0;
		for(i = 0; i < b+1; i++) {
			gotoxy(1+e,2+d);
			switch(buffer[i]) {
			case 0xD:
				d++;
				e = 0;
				break;
			default:
				cprintf("%c",buffer[i]);
				e++;
				break;
			}
			if(e > 70) {
				buffer[i+1] = 0xD;
			}
			if(d > 16) {
				break;
			}
		}

		if(f != 1) {
			a++;
			b++;
		} else {
			a = 0;
			f = 0;
		}
	}

	fp = fopen("OUT.ASM","w");
	if(!fp) {
		return -2;
	}
	fwrite(buffer,sizeof(char),b,fp);
	fclose(fp);

	clrscr();
	free(buffer);
	return 0;
}
