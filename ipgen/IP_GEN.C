#include <stdio.h>

typedef unsigned char byte;
typedef unsigned short word;
word far *clock = (word far *)0x0000046CL;

int main(void) {
	/*Seed*/
	srand(*clock);
	printf("IP_GEN 1.0 - Random IPv4 and MAC adress\n");
	printf("MAC Adress: %x:%x:%x:%x:%x:%x\n",
	(byte)rand(),(byte)rand(),(byte)rand(),
	(byte)rand(),(byte)rand(),(byte)rand());
	printf("IPv4 Adress: %u.%u.%u.%u\n",
	(byte)rand(),(byte)rand(),(byte)rand(),
	(byte)rand());
	return 0;
}