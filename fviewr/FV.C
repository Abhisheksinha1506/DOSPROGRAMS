#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
#include <dos.h>
#include "DFILE.H"

const char* mainText[16] = {
	"Disk information and status",
	"File data",
	"Available sectors:",
	"Sector size:",
	"Sectors per cluster:",
	"Total clusters:",
	"Total drive size:",
	"Drive "
};

const char* buttonText[16] = {
	" \x11 File Path \x10 ",
	" \x11 Description \x10 ",
	" \x11 Play \x10 ",
	" \x11 Settings \x10 "
};

mainDriveInfo mainDrive;
fileInfo fileMain;

/*USE ONLY FOR IMPLEMENTED IMAGES, OTHERWISE BAD THINGS COULD HAPPEN*/
char playable;

/*
0	Unknown
1	BMP
2	MZ
*/
int getFileType(FILE *stream) {
	char am[2];
	am[0] = fgetc(stream);
	am[1] = fgetc(stream);
	if(am[0] == 'B' && am[1] == 'M') {
		playable = 0;
		return 1;
	}
	else if(am[0] == 'M' && am[1] == 'Z') {
		playable = 0;
		return 2;
	}
	else {
		playable = 0;
		return 0;
	}
}

int main(void) {
	register size_t aReg;
	register size_t bReg;
	register size_t cReg;
	instance btnInstance[16];
	clrscr();
	initMouse();
	/*Get data*/
	getdate(&mainDrive.mi_date);
	getdfree(mainDrive.current_drive,
	&mainDrive.mi_dfree[mainDrive.current_drive]);

	/*Set everything in color*/
	textcolor(0xB); textbackground(0x1);
	for(aReg = 0; aReg < 80*25; aReg++) {
		cprintf(" ");
	}

	/*Draw the margin*/
	/*Corners*/
	gotoxy(1,1);	printf("%c",0xC9);
	gotoxy(80,1);	printf("%c",0xBB);
	gotoxy(1,23);	printf("%c",0xC8);
	gotoxy(80,23);	printf("%c",0xBC);
	/*Complementary*/
	gotoxy(1,3);	printf("%c",0xCC);
	gotoxy(1,7);	printf("%c",0xCC);
	gotoxy(80,3);   printf("%c",0xB9);
	gotoxy(80,7);	printf("%c",0xB9);
	for(aReg = 1; aReg < 79; aReg++) {
		gotoxy(1+aReg,1);
		cprintf("%c",0xCD);
		gotoxy(1+aReg,3);
		cprintf("%c",0xCD);
		gotoxy(1+aReg,7);
		cprintf("%c",0xCD);
		gotoxy(1+aReg,23);
		cprintf("%c",0xCD);
	}
	for(aReg = 2; aReg < 23; aReg++) {
		if(aReg != 3 && aReg != 7) {
			gotoxy(1,aReg);		printf("%c",0xBA);
			gotoxy(80,aReg);	printf("%c",0xBA);
		}
	}

	/*OS information*/
	gotoxy(43,2);
	cprintf("MS-DOS %u.%u",
	_osmajor,
	_osminor);

	/*Drive information*/
	gotoxy(2,4);
	cprintf("%s %u of %u",
	mainText[2],
	mainDrive.mi_dfree[mainDrive.current_drive].df_avail,
	mainDrive.mi_dfree[mainDrive.current_drive].df_total);
	gotoxy(43,4);
	cprintf("%s %u bytes",
	mainText[3],
	mainDrive.mi_dfree[mainDrive.current_drive].df_bsec);
	gotoxy(2,5);
	cprintf("%s %u",
	mainText[4],
	mainDrive.mi_dfree[mainDrive.current_drive].df_sclus);
	gotoxy(43,5);
	cprintf("%s %u",
	mainText[5],
	mainDrive.mi_dfree[mainDrive.current_drive].df_total/
	mainDrive.mi_dfree[mainDrive.current_drive].df_sclus);
	gotoxy(2,6);
	cprintf("%s %uB",
	mainText[6],
	mainDrive.mi_dfree[mainDrive.current_drive].df_total*
	mainDrive.mi_dfree[mainDrive.current_drive].df_bsec);

	/*Get drive letter*/
	gotoxy(43,6);
	cprintf(mainText[7]);
	if(mainDrive.current_drive == 0) {
		printf("C");
	}
	else {
		printf("%c",('A'+mainDrive.current_drive)-1);
	}

	/*Time and date*/
	gotoxy(2,2);
	cprintf("%d/%d/%d",
	mainDrive.mi_date.da_year,
	mainDrive.mi_date.da_day,
	mainDrive.mi_date.da_mon);

	/*Draw header text, for each section*/
	/*Markup text*/
	textcolor(0x1); textbackground(0xB);
	gotoxy(40-(strlen(mainText[0])/2),3);	cprintf("%s",mainText[0]);
	gotoxy(40-(strlen(mainText[1])/2),7);	cprintf("%s",mainText[1]);

	/*Reset color*/
	textcolor(0xB); textbackground(0x1);

	bReg = 2;
	for(aReg = 0; aReg < 4; aReg++) {
		drawButton(0xE,0xC,0x1,bReg+2,24,
		buttonText[aReg],&btnInstance[aReg]);
		bReg += strlen(buttonText[aReg])+2;
	}

	while(!kbhit()) {
		/*Update time*/
		gettime(&mainDrive.mi_time);
		gotoxy(23,2);
		cprintf("%u:%u:%u:%u ",
		mainDrive.mi_time.ti_hour,
		mainDrive.mi_time.ti_min,
		mainDrive.mi_time.ti_sec,
		mainDrive.mi_time.ti_hund);
		/*non-Constant draw of buttons*/
		bReg = 0;
		for(aReg = 0; aReg < 4; aReg++) {
			getMouse(&mouseDef);
			mouseToInstance(&mouseDef,&btnInstance[aReg]);
			gotoxy(40,10+aReg);
			if(btnInstance[aReg].mouseStatus.clickLeft != 0
			&& btnInstance[aReg].mouseStatus.hover != 0){
				textcolor(0xB);	textbackground(0x1);
				switch(aReg) {
					case 0:
						/*Print choose file dialog*/
						strcpy(fileMain.fileName,drawInput(2,8,11));
						if(fileMain.stream) {
							fclose(fileMain.stream);
						}
						fileMain.stream = fopen(fileMain.fileName,"rb");
						if(!fileMain.stream) {
							drawButton(0xE,0xC,0x1,30,12,"Can't Open file!",NULL);
							getch();
						}
						fileMain.size = 0;
						while(fgetc(fileMain.stream) != EOF) {
							fileMain.size++;
						}
						fseek(fileMain.stream,SEEK_SET,0);
						goto no;
					case 1:
						/*Describe file*/
						gotoxy(2,8);
						cprintf("Filename: %s",fileMain.fileName);
						gotoxy(23,8);
						cprintf("Size: %lluB (%luKB)",fileMain.size,fileMain.size/1000);
						gotoxy(43,8);
						cprintf("Type: ");
						switch(getFileType(fileMain.stream)) {
							case 1:
								cprintf("Bitmap");
								break;
							case 2:
								cprintf("MZ Executable");
								break;
							default:
								cprintf("Unknown");
								break;
						}
						goto yes;
					case 3:
						if(playable == 0) {
							/*something*/
						}
						else {
							gotoxy(2,8);
							cprintf("Unplayable media");
						}
						goto yes;
					default:
						goto yes;
				   }
				   yes:
				   textcolor(0xB); textbackground(0x1);
				   while(!kbhit()) {
					gettime(&mainDrive.mi_time);
					gotoxy(23,2);
					cprintf("%u:%u:%u:%u ",
					mainDrive.mi_time.ti_hour,
					mainDrive.mi_time.ti_min,
					mainDrive.mi_time.ti_sec,
					mainDrive.mi_time.ti_hund);
				   }
				   getch();
				   no:
				   textcolor(0xB); textbackground(0x1);
				   clearScreen(2,8,79,23,' ');
			}
			bReg += strlen(buttonText[aReg])+2;
		}
		/*Reset text colours*/
		textcolor(0xB);	textbackground(0x1);
	}
	clrscr();
	for(aReg = 0; aReg < 64; aReg++) {
		printf("+(%x)-(%c)+",aReg,aReg);
	}
	endMouse();
	return 0;
}