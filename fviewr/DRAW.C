void _Cdecl drawButton(byte cl,	/*color*/
			    byte bg,	/*background*/
			    byte pbg,	/*"parent" background*/
			    byte x,
			    byte y,
			    const char* s,
			    instance * tas) {
	register size_t a;
	textcolor(cl);	textbackground(bg);
	gotoxy(x,y);
	cprintf(s);
	/*Draw shade*/
	gotoxy(x+1,y+1);
	/*Set color*/
	textcolor(0x0);	textbackground(pbg);
	for(a = 0; a < strlen(s); a++) {
		cprintf("%c",0xDF);
	}
	gotoxy(x+strlen(s),y);
	cprintf("%c",0xDC);
	/*Get mouse position and status*/
	getMouse(&mouseDef);
	/*Now use A to calculate if clicked*/
	/*Create a box instance*/
	tas->box.fy = y-1;
	tas->box.fx = x-1;
	tas->box.ty = y-1;
	tas->box.tx = (x+strlen(s))-1;
	/*if(mouseDef.y == y-1 &&
	   mouseDef.x > x-1 &&
	   mouseDef.x < (x+strlen(s))-1) {
		a = 1;
		t.mouseStatus.hover = 1;
	}
	else {
		a = 0;
		t.mouseStatus.hover = 0;
	}*/
	return;
}

char * _Cdecl drawInput(size_t x,
		 size_t y,
		 char wide) {
	char *c;
	char t;
	c = (char *)malloc(wide);
	gotoxy(x+1,y+1);
	textcolor(0x0);	textbackground(0xF);
	for(t = 0; t < wide; t++) {
		cprintf(" ");
	}
	gotoxy(x+1,y+1);
	scanf("%s",c);
	return c;
}

void _Cdecl clearScreen(size_t fromX,
		 size_t fromY,
		 size_t toX,
		 size_t toY,
		 char c) {
	size_t x,y;
	for(x = fromX; x < toX; x++) {
		for(y = fromY; y < toY; y++) {
			gotoxy(x,y);
			cprintf("%c",c);
		}
	}
	return;
}

void _Cdecl drawList(word fromX,
		     word fromY,
		     byte col,
		     byte bg,
		     byte scol,
		     byte sbg,
		     word maxcap,
		     char *s) {
	char *t;
	size_t ab = 0;
	size_t df;
	/*Time to do the list*/
	t = (char *)strtok(s,",");
	textcolor(col); textbackground(bg);
	while(t != NULL) {
		gotoxy(9,21);
		gotoxy(fromX,fromY+ab);
		getMouse(&mouseDef);
		if(mouseDef.x > fromX-1 && mouseDef.y == fromY+ab
		&& mouseDef.x < (fromX+maxcap)+1) {
			textcolor(scol);	textbackground(sbg);
		}
		else {
			textcolor(col);		textbackground(bg);
		}
		cprintf("%u%s",ab,t);
		for(df = 0; df < maxcap-strlen(t); df++) {
			cprintf(" ");
		}
		ab++;
		t = (char *)strtok(NULL,",");
	}
	free(t);
	/*Reset back our colours*/
	textcolor(col); textbackground(bg);
	return;
}