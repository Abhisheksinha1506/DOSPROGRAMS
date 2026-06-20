#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

/*SLAMJACK IDE*/

typedef unsigned char byte;
typedef unsigned short word;
typedef unsigned long dword;
typedef unsigned long long qword;

int main(void) {
	static qword a; /*Current position (of cursor) in buffer*/
	static qword b; /*Max buffer lenght (last character position)*/
	static qword c;
	static qword d;
	static qword e;
	static qword f;
	static qword g;
	static qword h;
	
	static qword i; /*Important iterator o_o*/
	
	static byte input;
	
	byte *buffer;
	
	clrscr(); /*Clear screen to leave no traces of console*/
	
	buffer = (byte *)malloc(32000);
	if(buffer == NULL) {
		return -1;
	}
	
	input = 0;
	a = 0; /*Current position in buffer*/
	b = 0;
	while(input != 0x1B) {
		printf("%s",buffer);
		input = getch();
		a++;
		b++;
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
	
	clrscr();
	free(buffer);
	return 0;
}
