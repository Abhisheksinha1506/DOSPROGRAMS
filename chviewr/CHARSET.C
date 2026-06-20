#include <stdio.h>
#include <conio.h>

int main(void) {
	int i;
	int i2;
	unsigned char offset = 0;
	unsigned char input = 0;
	while(input != 0x1B) {
		clrscr();
		gotoxy(1,2);
		for(i = offset+32; i < offset+200; i++) {
			i2 = (i-(offset-32))-7;
			if(i > 255) {
				break;
			}
			printf("0x%X:[%c] ",i,i);
			if(i2%8 == 0) {
				printf("\n");
			}
		}
		gotoxy(1,25);
		printf("INPUT: %x  ",input);
		input = getch();
		switch(input) {
			case 0:
				input = getch();
				switch(input) {
					case 0x48: /*UP*/
						offset -= 8;
						break;
					case 0x50: /*DOWN*/
						offset += 8;
						break;
					case 0x4B: /*LEFT*/
						offset--;
						break;
					case 0x4D: /*RIGHT*/
						offset++;
						break;
					default: /*UNKNOWN*/
						break;
				}
				break;
		}
	}
	return 0;
}