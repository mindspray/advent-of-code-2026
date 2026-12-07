#include <stdio.h>
//#include <stdlib.h>

#define NL printf("\n");

void print_int_array(int k, int array[]);
void roytoi(int count, char path_chars[], int path_ints[]);

int main(void){
	FILE* file = fopen("./input.txt", "r");
	int c, count = 0;

	while((char)(c = fgetc(file)) != EOF){
		count++;
	}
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
	
	/* 
		I need to first generate an offset array. As in, how far is the next char from the current in the 'roygbv' ring.
		Reading each character, i could switch it to its enum identifier.

		Actually first I need to simply create an array integer to create the offset from. i think.
		Done. Now the offsets. Or do I even need them?
		Right now I start at R, 0. Now we see g, 3. The previous element was 0, so the 3 is really a 3.
		Another way to achieve this is to "walk" from 0 to 3, adding the final count of 3 to the total.
		Just walked 3, Total is 3, onto next.
		Now we see g, 3. The previous element was 3. I know that if an element is equal to itself it must necessarily walk 6.
		I can add 6 to the total with this knowledge.
		Just walked 6 (or jut added 6, w/e). Total is 9. onto next.
		I see r, 0. The previous element was 3. That's a walk of 3.
		I can add 3 to 9, Total is now 12. Onto next.
		Ok we can see we need the enum or mod. lol i had a misunderstnding, i assumed enums implicitly acted as mods when going past their max.

	*/
	enum { r, o, y, g, b, v }; // might not even need an enum. maybe just switch/case
	int total = 0;
	int walk = 0;
	for(int i = 0; i < count; i++){ // for every int 3300135...
		// printf("Step %d ", i);
		printf("%d -> %d ", (walk%6), path_ints[i]);
		int start = walk;
		if(path_ints[i] == (walk%6)) {
			walk += 6;
			//total += walk;
			for (int k = 0; k < 6; k++) printf("*tap..* ");
			printf("\n\tIt's a long walk! 6 steps, total is now %d\n", walk);
			continue;
		}
		while((walk % 6) != path_ints[i]) {
			walk++;
			printf("*tap..* ");
		}
		//total += (walk %6);
		printf("\n\ttook %d steps, total is now %d\n", (walk-start), walk);
	}
	
	printf("total walk is %d", total);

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

