void die(char * reason) {
	clrscr();
	gotoxy(1,1);
	printf(reason);
	abort();
}

char * getXMLValue(FILE *stream, char * param) {
	register short aReg;
	register char * read;
	read = (char *)malloc(256);
	if(read == NULL) {
		die("Unallocable variable in GET XML VALUE");
	}
	for(;;) {
		for(aReg = 0; aReg < 256; aReg++) {
			read[aReg] = 0x0;
		}
		while(read[0] != '<') {
			read[0] = fgetc(stream);
			if(read[0] == EOF) {
				return 0;
			}
		}
		aReg = 0;
		while(read[aReg-1] != '>') {
			read[aReg] = fgetc(stream);
			if(read[aReg] == EOF) {
				return 0;
			}
			aReg++;
		}
		read[aReg-1] = 0x0;
		if(strcmp(read, param) == 0) {
			break;
		}
	}
	/*Now lets get our data*/
	fscanf(stream, "%[^\<]s", read);
	return read;
}

void clearScreen(char cs, int fromX, int fromY, int toX, int toY) {
	register int aReg,cReg;
	for(aReg = fromX; aReg < toX; aReg++) {
		for(cReg = fromY; cReg < toY; cReg++) {
			gotoxy(aReg+1,cReg+1);
			cprintf("%c", cs);
		}
	}
	return;
}