#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

int n, on, m, v;
char car, ocar, code[90], ocode[90], memory[90], *mem[90];
void* value[90];
bool quot1, quot2;
bool t_exe, t_show, t_stock, t_txt, t_store, show_txt;
ifstream file;

void lexicon(){
	if(car != '\n') code[n] += car;
	switch(car){
		case '\n':
			file >> ws;
			if(t_store){
				memory[m] = *code;
				m++;
				t_store = false;
			}
			if(t_show){
				for(int x = 0; x <= 89; x++){
					if(*code == memory[x]){
						*mem = (char*)value[x];
						cout << *mem;
					}
				}
				t_show = false;
			}
			if(t_stock){
				for(int x = 0; x <= 89; x++){
					if(*code == memory[x]){
						while(cin.get(ocar) && ocar != '\n'){
							ocode[on] += ocar;
							on++;
						}
						value[v] = (void*)ocode;
						v++;
						break;
					}
				}
				t_stock = false;
			}
			for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
			n = -1;
			break;
		case ' ':
			if(quot1) break;
			for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
			n = -1;
			break;
		case ':':
			for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
			n = -1;
			break;
		case '{':
			for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
			n = -1;
			break;
		case '\"':
			if(quot1){
				for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
				n = -1;
				quot1 = false;
				t_txt = false;
				show_txt = false;
				t_show = false;
				quot2 = true;
				break;
			}
			if(t_show){
				show_txt = true;
			}
			if(!quot1){
				quot1 = true;
			}
			for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
			n = -1;
			break;
		default:
			if(quot1) t_txt = true;
			break;
	}
}

void syntax(){
	if(code[0] == 'p' && code[1] == 'r' &&  code[2] == 'i' && code[3] == 'm' && code[4] == 'u' && code[5] == 's'){
		t_exe = true;
		for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
		n = -1;
		return;
	}
	if(code[0] == 's' && code[1] == 'c' &&  code[2] == 'r' && code[3] == 'i' && code[4] == 'b' && code[5] == 'o'){
		t_show = true;
		for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
		n = -1;
		return;
	}
	if(code[0] == 'l' && code[1] == 'e' &&  code[2] == 'g' && code[3] == 'o'){
		t_stock = true;
		for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
		n = -1;
		return;
	}
	if(code[0] == 'r' && code[1] == 'e' &&  code[2] == 's'){
		t_store = true;
		for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
		n = -1;
		return;
	}
	return;
}

void execute(){
	if(t_exe && t_show){
		if(show_txt && t_txt){
			cout << car;
		}
	}
	
}

int main(int argc, char** argv){
	file.open("taker.mtl");

	while(file.get(car)){
		lexicon();
		syntax();
		execute();
		n++;
	}

	for(int i = 0; i <= 89; i++) code[i] = (char)NULL;
	n = 0;
	file.close();
	return 0;
}
