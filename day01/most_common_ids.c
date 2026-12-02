#include <stdio.h>
#include <stdbool.h>
#define LINELEN 5
int ctoi(char c){
	int i;
	switch (c){
		case '0':		i = 0; break;
		case '1':		i = 1; break;
		case '2':		i = 2; break;
		case '3':		i = 3; break;
		case '4':		i = 4; break;
		case '5':		i = 5; break;
		case '6':		i = 6; break;
		case '7':		i = 7; break;
		case '8':		i = 8; break;
		case '9':		i = 9; break;
	}
	return i;
}

int power(int n, int k){
	int ans = n;
	if (k == 0) return 1;
	if (k == 1) return n;
	if (k > 1) for (int i=1; i<k; i++) ans*=n;
	return ans;
}

int get_linecount(FILE* file){ int linecount = 0;
	char c;
	while ((char)(c = fgetc(file)) != EOF)
		if ((char)c == '\n') 
			linecount++;
	fseek(file, 0, SEEK_SET);

	return linecount-1;
}

// =================== above is fine =============

int reconstruct_number(int line[LINELEN], int place){
	int result = 0;
	int placeholder = place;
	while(place > 0){
		result += power(10, place) * line[placeholder-place];
		place--;
	}
	result += line[placeholder];
	return result;
}

void fill_linenums_array(FILE* file, int linenums_array[]){
	int col = 0;
	int count = 0; int ch;
	
	while ((char)(ch = fgetc(file)) != EOF){
		int line[LINELEN];
		if ((char)ch == '\n') {
			if(col < 1) break;
			int reconstruct = reconstruct_number(line, col-1);
			linenums_array[count] = reconstruct;
			reconstruct = 0;
			col = 0;
			count++;
			for(int i = 0; i < LINELEN; i++) line[i] = 0;
		} else {
			line[col] = ctoi((char)ch);
			col++;
		}
	}
	fseek(file, 0, SEEK_SET);
}

void print_int_array(int k, int array[k]){
	printf("{ ");
	for (int i = 0; i < k; i++) printf("%d ", array[i]);
	printf(" }\n");
}

int get_min(int k, int array[k]){
	int min = array[0];
	int* minimum = &min;
	for(int i = 0; i < k; i++) {
		//min = array[i];
		//printf("checking if %d < %d\n", min, array[i]);
		min = (min < array[i]) ? min : array[i];
	}
	printf("found min: %d\n", min);
	return *minimum;
}

int get_max(int k, int array[k]){
	int max = 0;
	for(int i=0; i<k; i++) {
		if(array[i] > 0) max = (max > array[i]) ? max : array[i];
	}
	printf("found max: %d\n", max);
	return max;
}

bool contains(int k, int array[k], int n){
	for (int i = 0; i < k; i++){
		if (array[i] == n) return true;
	}

	return false;
}

int num_of_uniques(int k, int array[k]){
	int seen[k];
	int count = 0;
	seen[0] = array[0];
	for (int i = 0; i < k; i++){
		printf("Now checking %d. ", array[i]);
		if (!contains(k, seen, array[i])){
			printf("New to me!\n");
			seen[i+1] = array[i];
			count++;
		} else {
			printf("Seen it\n");
		}
	}
	return count;
}

// something is wrong with this
void build_frequency_array(int k, int array[k], int n, int freq_array[n]){
	for(int i = 0; i < k; i++){
		freq_array[array[i]]++;
	}
}


int get_highest_val_position(int range, int frequency[range]){
	int position = 0;
	int max = frequency[0];
	for (int i = 0; i < range; i++){
		max = (max > frequency[i] ? 0 : max);	
		position = i;
	}
	return position;
}
	// I have severely misunderstood this. I am creating frequency[linecount] but if i have
	// two lines, 123 and 456, i don't need 2 spaces in my array, I need 456-123 spaces, and then index those numbers i see.
	// terrible approach but i can't think of anything better at the moment. huge empty space wasted but w/e.
	
	// If i do this approach I need to get a min and max.
int main(void){
	FILE* file = fopen("./input.txt", "r");
	int linecount = get_linecount(file);
	int linenums_array[linecount];

	fill_linenums_array(file, linenums_array);
	// print_int_array(linecount, linenums_array);
	
	/* go back to start of file */
	//fseek(file, 0, SEEK_SET);
	int uniques = num_of_uniques(linecount, linenums_array);
	printf("uniques: %d\n", uniques);
	
	//int minimum = get_min(linecount, linenums_array);
	//int maximum = get_max(linecount, linenums_array);
	
	//int range = maximum - minimum;
	//printf("range: %d\n", range);
	//int frequency[range];

	//printf("test");
	//for (int i = 0; i < range; i++) frequency[i] = 0;
	
	//build_frequency_array(linecount, linenums_array, range, frequency);
	//int highest_pos = get_highest_val_position(range, frequency);
	//print_int_array(range, frequency);
	//printf("#1 %d", linenums_array[highest_pos]);

	printf("\n");
	fclose(file);
	return 0;
}

