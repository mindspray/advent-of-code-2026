#include <stdio.h>
//#include <stdlib.h>

#define NL printf("\n");

void print_int_array(int k, int array[]);
void roytoi(int count, char path_chars[], int path_ints[]);

int main(void){
	FILE* file = fopen("./input.txt", "r");
	int c, count = 0;

	while((char)(c = fgetc(file)) != EOF) count++;
	fseek(file, 0, SEEK_SET);

	char path_chars[count];

	count = 0;
	while((char)(c = fgetc(file)) != EOF){
		if (c == '\n') break;
		path_chars[count] = c;
		count++;
	}
	fseek(file, 0, SEEK_SET);
	
	int path_ints[count];
	roytoi(count, path_chars, path_ints);
	print_int_array(count, path_ints);
	
	int walk = 0;
	for(int i = 0; i < count; i++){ // for every int 3300135...
		printf("%d -> %d ", (walk%6), path_ints[i]);
		int start = walk;
		if(path_ints[i] == (walk%6)) {
			walk += 6;
			for (int k = 0; k < 6; k++) printf("*tap..* ");
			printf("\n\tIt's a long walk! 6 steps, total is now %d\n", walk);
			continue;
		}
		while((walk % 6) != path_ints[i]) {
			walk++;
			printf("*tap..* ");
		}
		printf("\n\ttook %d steps, total is now %d\n", (walk-start), walk);
	}

	NL
	fclose(file);
	
    return 0;
}

int royswitch(char c){
	switch(c){
			case 'r':	return 0;
			case 'o':	return 1;
			case 'y':	return 2;
			case 'g':	return 3;
			case 'b': 	return 4;
			case 'v':	return 5;
		}
	return 0;
}

void roytoi(int count, char path_chars[], int path_ints[]){
	for(int i = 0; i < count; i++){ // for every letter rggrrogv...
		path_ints[i] = royswitch(path_chars[i]);
	}
}

void print_int_array(int k, int array[]){
	for (int i = 0; i < k; i++)printf("%d", array[i]);
	NL
}

