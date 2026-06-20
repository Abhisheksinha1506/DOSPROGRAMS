void _Cdecl initMouse(void) {
	in.x.ax = 0;
	in.x.bx = 0;
	int86(0x33,&in,&out);
	/*Lets know how many buttons we have*/
	if((out.x.bx & 2) != 0) {
		mouseDef.buttons = 2;
	}
	else if((out.x.bx & 3) != 0) {
		mouseDef.buttons = 3;
	}
	/*Cursor is now visible by default
	because i want it to be so*/
	in.x.ax = 1;
	int86(0x33,&in,&out);
	return;
}

void _Cdecl mouseToInstance(mouseInfo *x, instance *t) {
	t->mouseStatus.clickMiddle	=	x->bMiddle;
	t->mouseStatus.clickLeft	=	x->bLeft;
	t->mouseStatus.clickRight	=	x->bRight;
	if(x->x > t->box.fx-1 &&
	   x->x < t->box.tx+1 &&
	   x->y > t->box.fy-1 &&
	   x->y < t->box.ty+1) {
		t->mouseStatus.hover = 1;
	}
	else {
		t->mouseStatus.hover = 0;
	}
	return;
}

void _Cdecl getMouse(mouseInfo *x) {
	in.x.ax = 3;
	int86(0x33,&in,&out);
	x->rx = out.x.cx;
	x->ry = out.x.dx;
	x->x = (x->rx/8);
	x->y = (x->ry/8);
	/*Lets get both button status*/
	in.x.ax = 3;
	int86(0x33,&in,&out);
	/*Left button*/
	if((out.x.bx & 1) != 0) {
		x->bLeft = 1;
	}
	else {
		x->bLeft = 0;
	}
	if((out.x.bx & 2) != 0) {
		x->bRight = 1;
	}
	else {
		x->bRight = 0;
	}
	if((out.x.bx & 4) != 0) {
		x->bMiddle = 1;
	}
	else {
		x->bMiddle = 0;
	}
	return;
}

void _Cdecl endMouse(void) {
	in.x.ax = 2;
	int86(0x33,&in,&out);
	return;
}