#include <stdio.h>

#define NL printf("\n");

void print_int_array(int k, int array[]);
void roytoi(int count, char path_chars[], int path_ints[]);
void sort_asc(int count, int path_ordered[count]);
void sort_desc(int count, int path_ordered[count]);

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
	//print_int_array(count, path_ints);
	int path_ordered[count];
	// turn 0's to 6's
	for (int i = 0; i < count; i++){
		path_ordered[i] = (!path_ints[i]) ? 6 : path_ints[i];
	}
	// Sort path_ordered from greatest to least
	/* 
		Ok sorting algorithms, the bread and butter of programmers.
		I've done a quick sort before I think, I can do this. Well it doesn't need to be a quick sort. It can just be a simple one.
		Check element, check if greater against next, take greater of the two. Continue down the line.
		switch places of the greatest with the last element (well, start. so maybe check array backwards)
		continue and replace the 2nd to last on the 2nd pass, etc..
	*/
	print_int_array(count, path_ordered);
	NL
	sort_desc(count, path_ordered);
	NL
	print_int_array(count, path_ordered);
	NL
	// turn 6's to 0's
	for (int i = 0; i < count; i++){
		path_ordered[i] = (path_ordered[i] == 6) ? 0 : path_ordered[i];
	}

	 int walk = 0;
	 for(int i = 0; i < count; i++){ // for every int 3300135...
	 	printf("%d -> %d ", (walk%6), path_ordered[i]);
	 	int start = walk;
	 	if(path_ordered[i] == (walk%6)) {
	 		walk += 6;
	 		for (int k = 0; k < 6; k++) printf("*tap..* ");
	 		printf("\n\tIt's a long walk! 6 steps, total is now %d\n", walk);
	 		continue;
	 	}
	 	while((walk % 6) != path_ordered[i]) {
	 		walk++;
	 		printf("*tap..* ");
	 	}
	 	printf("\n\ttook %d steps, total is now %d\n", (walk-start), walk);
	 }

	NL
	fclose(file);
	
    return 0;
}

void sort_asc(int k, int array[k]){
	int place = 0;					// V
	for(int i = 0; i < k; i++){		// 3366135143156...
		for(int j = 0; j < k; j++){ //  ^ 
			if (array[j] > array[j+1]){
				place = array[j+1];
				array[j+1] = array[j];
				array[j] = place;
			}
		}
	}
}
void sort_desc(int k, int array[k]){
	int place = 0;
	for(int i = (k-1); i > 0; i--){
		for(int j = (k-1); j > 0; j--){
			if (array[j] > array[j-1]){
				place = array[j-1];
				array[j-1] = array[j];
				array[j] = place;
			} 
		}
	}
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

