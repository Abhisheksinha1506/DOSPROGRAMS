#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "xml.h"

#define MAX_LENGTH 128

unsigned short numberOfProducts = 0;
unsigned long int totalMoney = 0;
unsigned long long productTable = 0;
unsigned char currentMenu = 1;

unsigned char exitCode = 0;
unsigned char displayCode = 0;

typedef struct productInfo {
	char * name;
	char * id;
	unsigned long int cost;
	signed long int units;
}productInfo;

char * hotKeys[8] = {
	"ESC\0",
	"F1\0",
	"F2\0",
	"F3\0",
	"F4\0"
};

char * hotKeysFuncs[8] = {
	"Salir\0",
	"Venta\0",
	"Registro\0",
	"Opciones\0",
	"Ayuda\0"
};

productInfo product[32];

FILE *fp;
signed char input;
char * extendedInput;

int main(void) {
	register unsigned short bReg = 0;
	clrscr();
	extendedInput = (char *)malloc(MAX_LENGTH);
	if(extendedInput == NULL) {
		return -3;
	}
	for(bReg = 0; bReg != 4; bReg++) {
		if(hotKeys[bReg] == NULL || hotKeysFuncs[bReg] == NULL) {
			die("Cant init HOTKEYS");
		}
		else if(strlen(hotKeys[bReg]) == 0 || strlen(hotKeysFuncs[bReg]) == 0) {
			die("Cant size HOTKEYS");
		}
	}
	bReg = 0;
	fp = fopen("PRO.XML", "rb");
	if(!fp) {
		die("Locked or unexistant file");
	}

	while(product[bReg-1].name != 0 && product[bReg-1].id != 0) {
		product[bReg].name = (char *)malloc(MAX_LENGTH);
		product[bReg].id = (char *)malloc(MAX_LENGTH);
		if(product[bReg].name == NULL || product[bReg].id == NULL) {
			die("Wrong alloc");
		}
		if(bReg > 32) {
			break;
		}
		product[bReg].name = getXMLValue(fp, "nombre");
		product[bReg].id = getXMLValue(fp, "id");
		product[bReg].cost = atoi(getXMLValue(fp, "costo"));
		product[bReg].units = atoi(getXMLValue(fp, "unidades"));
		bReg++;
	}

	/*Save how many COMPLETE products we have*/
	numberOfProducts = bReg-1;
	fclose(fp);

	/*We got all our data, now its safe to do anything
	else with it
	gotoxy(1,25);
	for(bReg = 0; bReg < 80; bReg++) {
		cprintf("%x %c ", 128+bReg, 128+bReg);
	}*/

	/*First draw the bottom, because DOS messes the
	scrolling*/
	gotoxy(1,25);
	cprintf("%c", 0xc8);
	for(bReg = 0; bReg < 78; bReg++) {
		cprintf("%c", 0xcd);
	}
	cprintf("%c", 0xbc);

	/*The top part now (HAHA YOU CANT MESS THIS UP!)*/
	gotoxy(1,1);
	cprintf("%c", 0xc9);
	for(bReg = 0; bReg < 78; bReg++) {
		cprintf("%c", 0xcd);
	}
	cprintf("%c", 0xbb);

	/*0xBA now draw the vertical border*/
	for(bReg = 0; bReg < 22; bReg++) {
		gotoxy(1,bReg+2);
		cprintf("%c", 0xba);
		gotoxy(80,bReg+2);
		cprintf("%c", 0xba);
	}

	while(input != KEY_ESC) {
		if(input != 0x0) {
			input = 0x0;
		}
		clearScreen(32, 1, 1, 79, 23);
		for(bReg = 0; bReg < 5; bReg++) {
			if(currentMenu == bReg) {
				textcolor(128+0xf); textbackground(0x7);
			}
			else {
				textcolor(0x7); textbackground(0x0);
			}
			gotoxy(1+(bReg*12),25);
			cprintf("%s", hotKeys[bReg]);
			cprintf(" %s", hotKeysFuncs[bReg]);
			textcolor(0x7); textbackground(0x0);
		}
		switch(currentMenu) {
			case 1:
				while(exitCode != 1) {
					bReg = 0;
					for(;;) {
						extendedInput[bReg] = getch();
						gotoxy(bReg+2,(int)productTable+5);
						cprintf("%c",extendedInput[bReg]);
						if(extendedInput[bReg] == KEY_ENTER) {
							extendedInput[bReg] = 0x0;
							goto skipOv;
						}
						else if(extendedInput[bReg] == KEY_DOWN) {
							extendedInput[bReg] = 0x0;
							extendedInput[bReg-1] = 0x0;
							bReg -= 2;
						}
						else if(extendedInput[bReg] == KEY_ESC) {
							input = 0x0;
							currentMenu = 5;
							goto endPr;
						}
						bReg++;
					}
					skipOv:
					gotoxy(2,(int)productTable+5);
					cprintf("%s", extendedInput);
					for(bReg = 0; bReg < numberOfProducts; bReg++) {
						if(strcmp(product[bReg].id, extendedInput) == 0) {
							gotoxy(20,(int)productTable+5);
							cprintf(product[bReg].name);
							gotoxy(70,(int)productTable+5);
							cprintf("%ld",product[bReg].cost);
							totalMoney += product[bReg].cost;
							product[bReg].units--;
						}
					}
					gotoxy(2,4);
					cprintf("Subtotal: %ld pesos", totalMoney);
					gotoxy(40,4);
					cprintf("Total: %ld pesos",totalMoney+(totalMoney/16));
					productTable++;
					bReg = 0;
					if(productTable > 18) {
						clearScreen(32,1,4,79,23);
						productTable = 0;
					}
				}
				endPr:
				exitCode = 0;
				input = 0x0;
				productTable = 0;
				clearScreen(32,1,1,79,23);
				displayCode = 1;
				break;
			case 2:
				while(input != 0x1b) {
					gotoxy(2,2); cprintf("ID");
					gotoxy(20,2); cprintf("Nombre");
					gotoxy(60,2); cprintf("Costo");
					gotoxy(70,2); cprintf("Unidades");
					for(bReg = 0; bReg < numberOfProducts; bReg++) {
						gotoxy(2,3+bReg);
						cprintf(product[bReg].id);
						gotoxy(20,3+bReg);
						cprintf(product[bReg].name);
						gotoxy(60,3+bReg);
						cprintf("%ld", product[bReg].cost);
						gotoxy(70,3+bReg);
						cprintf("%ld",product[bReg].units);
					}
					input = getch();
				}
				exitCode = 0;
				input = 0x0;
				clearScreen(32,1,1,79,23);
				displayCode = 1;
				break;
			default:
				if(displayCode == 1) {
					clearScreen(32,1,1,79,23);
				}
				input = 0x0;
				displayCode = 0;
				break;
		}
		input = getch();
		switch(input) {
			case KEY_F1:
				currentMenu = 1;
				break;
			case KEY_F2:
				currentMenu = 2;
				break;
			case KEY_F3:
				currentMenu = 3;
				break;
			case KEY_F4:
				currentMenu = 4;
				break;
			default:
				currentMenu = 5;
				break;
		}
	}

	/*We end the program*/
	clrscr();

	/*Free all memory off*/
	for(bReg = 0; bReg != numberOfProducts; bReg++) {
		free(product[bReg].name);
		free(product[bReg].id);
	}
	free(extendedInput);
	return 0;
}