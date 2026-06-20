#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <dos.h>
#include <math.h>

unsigned short far *clock = (unsigned short far *)0x0000046CL;
unsigned char far *vgaMemory = (unsigned char far *)0xA0000000L;

#define plotPixel(x,y,color) vgaMemory[(y<<8)+(y<<6)+x] = color

static int textModeWide = 306;
static int textModeTall = 120;
static int textChars;

static int maxCountry = 32;

typedef struct tile {
	type:2; /*4 possible tiles*/
	owner:6; /*64 possible owner country*/
}tile;

typedef struct politie {
	color:5; /*32 colors max.*/
}politie;

union REGS in,out;

void drawButton(int x1, int y1, char color) {
	static int i2;
	static int a;
	static int b;
	/*Example button*/
	for(i2 = 0; i2 < 4; i2++) {
		for(a = 0; a < 16-(i2*2); a++) {
			for(b = 0; b < (14*8)-(i2*2); b++) {
				plotPixel((b+(x1+i2)),(a+(y1+i2)),(0x1C-(i2*4)));
			}
		}
	}
	for(a = 0; a < 8; a++) {
		for(b = 0; b < (14*8)-8; b++) {
			plotPixel((b+(x1+i2)),(a+(y1+i2)),color);
		}
	}
}

char getTile(tile *x, size_t a, size_t e) {
	static char type;
	type = x[(e*textModeWide)+a].type;
	return type;
}

int main(void) {
	tile *world;
	politie *politic;

	register size_t i;
	register size_t i2;

	register size_t a;
	register size_t b;
	register size_t c;

	static int oldVideo;
	char input;

	char viewMode = 0;

	srand(*clock);

	textChars = textModeWide*textModeTall;

	world = (tile *)malloc(sizeof(tile)*(textChars)); /*Allocate memory for
														world tiles*/
	if(world == NULL) {
		printf("Runtime error : Allocation error\n");
		return -1;
	}

	politic = (politie *)malloc(sizeof(politie)*maxCountry);
	if(politic == NULL) {
		printf("Runtime error : Allocation error\n");
		return -2;
	}

	/*Random generation*/
	for(i = 0; i < maxCountry; i++) {
		politic[i].color = i;
	}
	for(i = 0; i < textChars; i++) {
		if(rand()%100 > 30) {
			world[i].type = 1;
		} else {
			world[i].type = 0;
		}
	}
	for(i = 0; i < textChars; i++) {
		if(i > textModeWide && i < textChars-textModeWide) {
			a = (i%textModeWide); /*X*/
			b = (i/textModeWide); /*Y*/
			/*If there are unconnected islands, connect them!*/
			/*GET TILE ORDER (NUM IS ORDER OF GETTILE)
			1 2 3
			4 5 6
			7 8 9
			*/
			/*Island sorrounded by ocean*/
			/*	1 1 1
				1 0 1
				1 1 1	*/
			if(getTile(world,a-1,b-1) == 1
			&& getTile(world,a,b-1) == 1
			&& getTile(world,a+1,b-1) == 1
			&& getTile(world,a-1,b) == 1
			&& getTile(world,a,b) == 0
			&& getTile(world,a+1,b) == 1
			&& getTile(world,a-1,b+1) == 1
			&& getTile(world,a,b+1) == 1
			&& getTile(world,a+1,b+1) == 1) {
				world[(b*textModeWide)+a].type = 1;
			}
			/*Same with water*/
			/*	0 0 0
				0 1 0
				0 0 0	*/
			if(getTile(world,a-1,b-1) == 0
			&& getTile(world,a,b-1) == 0
			&& getTile(world,a+1,b-1) == 0
			&& getTile(world,a-1,b) == 0
			&& getTile(world,a,b) == 1
			&& getTile(world,a+1,b) == 0
			&& getTile(world,a-1,b+1) == 0
			&& getTile(world,a,b+1) == 0
			&& getTile(world,a+1,b+1) == 0) {
				world[(b*textModeWide)+a].type = 0;
			}
			/*Eliminate "bridges"*/
			/*	1 0 0
				0 1 0
				0 0 1	*/
			if(getTile(world,a-1,b-1) == 1
			&& getTile(world,a,b-1) == 0
			&& getTile(world,a+1,b-1) == 0
			&& getTile(world,a-1,b) == 0
			&& getTile(world,a,b) == 1
			&& getTile(world,a+1,b) == 0
			&& getTile(world,a-1,b+1) == 0
			&& getTile(world,a,b+1) == 0
			&& getTile(world,a+1,b+1) == 1) {
				world[((b-1)*textModeWide)+(a-1)].type = 0;
				world[((b+1)*textModeWide)+(a+1)].type = 0;
				world[(b*textModeWide)+a].type = 0;
			}
			/*Eliminate "bridges"*/
			/*	1 0 0
				0 1 0
				0 0 1	*/
			if(getTile(world,a-1,b-1) == 1
			&& getTile(world,a,b-1) == 0
			&& getTile(world,a+1,b-1) == 0
			&& getTile(world,a-1,b) == 0
			&& getTile(world,a,b) == 1
			&& getTile(world,a+1,b) == 0
			&& getTile(world,a-1,b+1) == 0
			&& getTile(world,a,b+1) == 0
			&& getTile(world,a+1,b+1) == 1) {
				world[((b-1)*textModeWide)+(a-1)].type = 0;
				world[((b+1)*textModeWide)+(a+1)].type = 0;
				world[(b*textModeWide)+a].type = 0;
			}
			/*	0 0 1
				0 1 0
				1 0 0	*/
			if(getTile(world,a-1,b-1) == 0
			&& getTile(world,a,b-1) == 0
			&& getTile(world,a+1,b-1) == 1
			&& getTile(world,a-1,b) == 0
			&& getTile(world,a,b) == 1
			&& getTile(world,a+1,b) == 0
			&& getTile(world,a-1,b+1) == 1
			&& getTile(world,a,b+1) == 0
			&& getTile(world,a+1,b+1) == 0) {
				world[((b+1)*textModeWide)+(a-1)].type = 0;
				world[((b-1)*textModeWide)+(a+1)].type = 0;
				world[(b*textModeWide)+a].type = 0;
			}
			/*Delete crosses*/
			/*	1 0 1
				0 1 0
				1 0 1	*/
			if(getTile(world,a-1,b-1) == 1
			&& getTile(world,a,b-1) == 0
			&& getTile(world,a+1,b-1) == 1
			&& getTile(world,a-1,b) == 0
			&& getTile(world,a,b) == 1
			&& getTile(world,a+1,b) == 0
			&& getTile(world,a-1,b+1) == 1
			&& getTile(world,a,b+1) == 0
			&& getTile(world,a+1,b+1) == 1) {
				world[((b+1)*textModeWide)+(a+1)].type = 0;
				world[((b+1)*textModeWide)+(a-1)].type = 0;
				
				world[((b-1)*textModeWide)+(a+1)].type = 0;
				world[((b-1)*textModeWide)+(a-1)].type = 0;
				
				world[(b*textModeWide)+a].type = 0;
			}
			/*Some variations*/
			/*	1 0 1
				0 1 0
				0 0 1	*/
			if(getTile(world,a-1,b-1) == 1
			&& getTile(world,a,b-1) == 0
			&& getTile(world,a+1,b-1) == 1
			&& getTile(world,a-1,b) == 0
			&& getTile(world,a,b) == 1
			&& getTile(world,a+1,b) == 0
			&& getTile(world,a-1,b+1) == 0
			&& getTile(world,a,b+1) == 0
			&& getTile(world,a+1,b+1) == 1) {
				world[((b+1)*textModeWide)+(a+1)].type = 0;
				/*world[((b+1)*textModeWide)+(a-1)].type = 0;*/
				
				world[((b-1)*textModeWide)+(a+1)].type = 0;
				world[((b-1)*textModeWide)+(a-1)].type = 0;
				
				world[(b*textModeWide)+a].type = 0;
			}
			/*	1 0 0
				0 1 0
				1 0 1	*/
			if(getTile(world,a-1,b-1) == 1
			&& getTile(world,a,b-1) == 0
			&& getTile(world,a+1,b-1) == 0
			&& getTile(world,a-1,b) == 0
			&& getTile(world,a,b) == 1
			&& getTile(world,a+1,b) == 0
			&& getTile(world,a-1,b+1) == 1
			&& getTile(world,a,b+1) == 0
			&& getTile(world,a+1,b+1) == 1) {
				world[((b+1)*textModeWide)+(a+1)].type = 0;
				world[((b+1)*textModeWide)+(a-1)].type = 0;
				
				/*world[((b-1)*textModeWide)+(a+1)].type = 0;*/
				world[((b-1)*textModeWide)+(a-1)].type = 0;
				
				world[(b*textModeWide)+a].type = 0;
			}
			/*Sea level drops!*/
			/*	1 1 1
				1 1 1
				1 1 1	*/
			/*if(getTile(world,a-1,b-1) == 1
			&& getTile(world,a,b-1) == 1
			&& getTile(world,a+1,b-1) == 1
			&& getTile(world,a-1,b) == 1
			&& getTile(world,a,b) == 1
			&& getTile(world,a+1,b) == 1
			&& getTile(world,a-1,b+1) == 1
			&& getTile(world,a,b+1) == 1
			&& getTile(world,a+1,b+1) == 1) {
				world[((b-1)*textModeWide)+(a-1)].type = 0;
				world[((b-1)*textModeWide)+(a)].type = 0;
				world[((b-1)*textModeWide)+(a+1)].type = 0;
				
				world[((b)*textModeWide)+(a-1)].type = 0;
				/*world[((b)*textModeWide)+(a)].type = 0;
				world[((b)*textModeWide)+(a+1)].type = 0;
				
				world[((b+1)*textModeWide)+(a-1)].type = 0;
				world[((b+1)*textModeWide)+(a)].type = 0;
				world[((b+1)*textModeWide)+(a+1)].type = 0;
			}*/
		}
	}
	/*Delete small artifacts left after the great purge*/
	for(i = 0; i < textChars; i++) {
		if(i > textModeWide && i < textChars-textModeWide) {
			a = (i%textModeWide); /*X*/
			b = (i/textModeWide); /*Y*/
			/*If there are unconnected islands, connect them!*/
			/*GET TILE ORDER (NUM IS ORDER OF GETTILE)
			1 2 3
			4 5 6
			7 8 9
			*/
			/*Island sorrounded by ocean*/
			/*	1 1 1
				1 0 1
				1 1 1	*/
			if(getTile(world,a-1,b-1) == 1
			&& getTile(world,a,b-1) == 1
			&& getTile(world,a+1,b-1) == 1
			&& getTile(world,a-1,b) == 1
			&& getTile(world,a,b) == 0
			&& getTile(world,a+1,b) == 1
			&& getTile(world,a-1,b+1) == 1
			&& getTile(world,a,b+1) == 1
			&& getTile(world,a+1,b+1) == 1) {
				world[(b*textModeWide)+a].type = 1;
			}
			/*Same with water*/
			/*	0 0 0
				0 1 0
				0 0 0	*/
			if(getTile(world,a-1,b-1) == 0
			&& getTile(world,a,b-1) == 0
			&& getTile(world,a+1,b-1) == 0
			&& getTile(world,a-1,b) == 0
			&& getTile(world,a,b) == 1
			&& getTile(world,a+1,b) == 0
			&& getTile(world,a-1,b+1) == 0
			&& getTile(world,a,b+1) == 0
			&& getTile(world,a+1,b+1) == 0) {
				world[(b*textModeWide)+a].type = 0;
			}
		}
	}
	for(i = 0; i < textChars; i++) {
		if(world[i].type == 0) {
			world[i].owner = rand()&31;
		}
	}

	in.h.ah = 0x0F; /*Save current video mode*/
	int86(0x10,&in,&out);
	oldVideo = out.h.al;
	in.h.ah = 0x00; /*Set video 0x13 mode*/
	in.h.al = 0x13;
	int86(0x10,&in,&out);

	/*Draw static stuff (that will never change) first*/
	/*Top blue bar*/
	for(i = 0; i < 8*320; i++) {
		plotPixel(i,0,0x20);
	}

	/*Windows Style GUI*/
	for(a = 0; a < 192; a++) {
		for(b = 0; b < 320; b++) {
			plotPixel(b,(a+8),0x1C);
		}
	}
	/*"Shadow" around the map*/
	for(i2 = 0; i2 < 4; i2++) {
		for(a = 0; a < ((textModeTall+8))-(i2*2); a++) {
			for(b = 0; b < ((textModeWide+8))-(i2*2); b++) {
				plotPixel(b+(1+i2),(a+(12+i2)),0x1C-(i2*4));
			}
		}
	}

	/*drawButton(4,147,0x1C);
	drawButton(4,174,0x1C);

	drawButton(114,147,0x1C);
	drawButton(114,174,0x1C);*/

	input = 0;
	while(input != 0x1B) {
		for(i = 0; i < textChars; i++) {
			a = ((i%textModeWide)); /*X*/
			b = ((i/textModeWide)); /*Y*/
			switch(world[i].type) {
			case 0:
				if(viewMode == 0) {
					c = 0x2F;
				} else {
					c = politic[world[i].owner].color;
				}
				break;
			case 1:
				c = 0x35;
				break;
			}
			plotPixel((a+5),(b+16),c);

			/*Sorrounded by ocean means darker ocean!*/
			if(getTile(world,a+1,b) == 1
			&& getTile(world,a,b+1) == 1
			&& getTile(world,a+1,b+1) == 1
			&& getTile(world,a-1,b-1) == 1
			&& getTile(world,a-1,b) == 1
			&& getTile(world,a,b-1) == 1
			&& getTile(world,a+1,b-1) == 1
			&& getTile(world,a-1,b+1) == 1
			&& getTile(world,a,b) == 1) {
				plotPixel((a+5),(b+16),0x20);
			}
		}
		input = getch();
		switch(input) {
			case 'S':
			case 's':
				if(viewMode == 0) {
					viewMode = 1;
				} else {
					viewMode = 0;
				}
				break;
		}
	}

	free(politic);
	free(world); /*Free memory*/

	in.h.ah = 0x00; /*Return to original video mode*/
	in.h.al = oldVideo;
	int86(0x10,&in,&out);

	printf("Thanks for playing World Simulator! :)\n"); /*:)*/
	return 0;
}
