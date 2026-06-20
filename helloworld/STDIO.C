/*Other functions*/
/*Print text on the screen*/
void print_text(char *string, byte color) {
	register word i = 0;
	print_char(string[i],color);
	while(string[i] != 0) {
		i++;
		print_char(string[i],color);
	}
	return;
}

/*Clear the screen*/
void clear_screen(void) {
	register word i;
	for(i = 0; i < text_screen_wide*text_screen_tall; i++) {
		/*Blank out, no color*/
		text_address[i] = 0x0000;
	}
	return;
}