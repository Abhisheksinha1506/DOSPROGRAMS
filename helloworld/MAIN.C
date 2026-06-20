/*LeafOS's Kernel Routines*/
#include "stdio.h"

int main(void) {
	clear_screen();
	print_text("Hello world\0",black+white);
	return 0;
}