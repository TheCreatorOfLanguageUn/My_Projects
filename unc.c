#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

int n, s;
char c, code[20], functions[4][20] = {"write", "read", "open", "close"};
bool apos, quot, text, chr;
FILE* in;

int error(const char *t) {
	printf("Error: %s", t);
	exit(1);
}

int search(const char *t) {
	for (int m = 0; m < 4; m++) {
		if(!strcmp(t, functions[m])) return m;
	}
	return -1;
}

void lex() {
	c = fgetc(in);
	if(c == '\"') {
		quot = !quot;
		if (quot) text = true;
		if (!quot) return;
	}
	if(c == '\'') {
		apos = !apos;
		if (apos) chr = true;
		if (!apos) return;
	}
	while(isalnum(c) || quot || apos && n < 20) { 
		code[n] = c;
		c = fgetc(in);
		if(c == '\"') {
			if (quot) text = true;
			quot = !quot;
		}
		if(c == '\'') {
			if (apos) chr = true;
			apos = !apos;
		}
		n++;
	}
}

void syn() {
	if(code[0] != 0) {
		printf("%s", code);
		s = search(code)+1;
		switch(s) {
			case 1:
				printf(" = WRITECONSOLE\n");
				break;
			case 2:
				printf(" = READCONSOLE\n");
				break;
			case 3:
				printf(" = OPENFILE\n");
				break;
			case 4:
				printf(" = CLOSEFILE\n");
				break;
		}
		if(text) {
			printf(" = TEXT\n");
			text = false;
		}
		for(int m = 0; m < 20; m++) code[m] = 0;
		n = 0;
	}
	if(c > 32 && c < 127) {
		printf("%c", c);
		switch (c) {
			case '\"':
				printf(" = QUOT\n");
				break;
			case '\'':
				printf(" = APOS\n");
				break;
			case '(':
				printf(" = LPAR\n");
				break;
			case ')':
				printf(" = RPAR\n");
				break;
		}
	}
}

void sem() {
	
}

int main(int argc, char **argv) {
	if (argc != 2) error("stlc <fichier.stl>");

	char *name = argv[1];
	int length = strlen(name);
	if (name[length-3] != 's' || name[length-2] != 't' ||name[length-1] != 'l') error("Ce n'est pas un fichier Steel.");

	in = fopen(name, "r");
	if (!in) error("Fichier introuvable.");

	while (!feof(in)) {
		lex();
		syn();
		sem();
	}
	fclose(in);
}
