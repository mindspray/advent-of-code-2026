#include <stdio.h>
#include <stdbool.h>
#define LINELEN 5
/* prototypes */
int ctoi(char c);
int power(int n, int k);
int get_linecount(FILE* file);
int reconstruct_number(int line[LINELEN], int place);
void fill_linenums_array(FILE* file, int linenums_array[]);
void print_int_array(int k, int array[k]);
int get_min(int k, int array[k]);
int get_max(int k, int array[k]);
bool contains(int k, int array[k], int n);
int num_of_uniques(int k, int array[k]);
int get_highest_val_position(int range, int frequency[range]);
void generate_unique_array(int k, int array[k], int unique_count, int uniques[unique_count]);
void build_frequency_array(int k, int array[k], int unique_count, int uniques[unique_count], int freq_array[unique_count]);


int main(void){
	FILE* file = fopen("./input.txt", "r");
	int linecount = get_linecount(file);
	int linenums_array[linecount];

	fill_linenums_array(file, linenums_array);
	// print_int_array(linecount, linenums_array);
	
	/* go back to start of file */
	//fseek(file, 0, SEEK_SET);
	int unique_count = num_of_uniques(linecount, linenums_array);
	int uniques[unique_count];

	generate_unique_array(linecount, linenums_array, unique_count, uniques);
	
	printf("uniques: %d\n", unique_count);
	
	//int minimum = get_min(linecount, linenums_array);
	//int maximum = get_max(linecount, linenums_array);
	
	//int range = maximum - minimum;
	//printf("range: %d\n", range);
	int frequency[unique_count];

	for (int i = 0; i < unique_count; i++) frequency[i] = 0;
	
	build_frequency_array(linecount, linenums_array, unique_count, uniques, frequency);
	/* 
		at this point I now have a unique number array, and a frequency chart that matches that array.
		Now I guess I need to get the indices of the top 3 most frequent, then print them? hm..
	
	*/
	
	
	//int highest_pos = get_highest_val_position(range, frequency);
	//print_int_array(range, frequency);
	//printf("#1 %d", linenums_array[highest_pos]);

	printf("\n");
	fclose(file);
	return 0;
}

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
	int count = 0;
	int ch;
	
	int line[LINELEN];
	while ((char)(ch = fgetc(file)) != EOF){
		if ((char)ch == '\n') {
			if(col < 1) break;
			linenums_array[count] = reconstruct_number(line, col-1);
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
		//printf("Now checking %d. ", array[i]);
		if (!contains(k, seen, array[i])){
			//printf("New to me!\n");
			seen[i+1] = array[i];
			count++;
		} else {
			//printf("Seen it\n");
		}
	}
	return count;
}


void generate_unique_array(int k, int array[k], int unique_count, int uniques[unique_count]){
	int count = 0;
	uniques[0] = array[0];
	for (int i = 0; i < k; i++){
		//printf("Now checking %d. ", array[i]);
		if (!contains(k, uniques, array[i])){
			//printf("New to me!\n");
			uniques[i+1] = array[i];
			count++;
		} else {
			//printf("Seen it\n");
		}
	}
}

// something is wrong with this
void build_frequency_array(int k, int array[k], int unique_count, int uniques[unique_count], int freq_array[unique_count]){
	/* for the unique array first digit, check against every element of full array.
		when match found, increment that i in freq_array[i];
	*/
	for(int i = 0; i < unique_count; i++){
		for (int j = 0; j < k; j++){
			if (uniques[i] == array[j]) freq_array[i]++;
		}
		//freq_array[array[i]]++;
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
	// I have severely misunderstood this. I am creating frequency[linecount] but if i have
	// two lines, 123 and 456, i don't need 2 spaces in my array, I need 456-123 spaces, and then index those numbers i see.
	// terrible approach but i can't think of anything better at the moment. huge empty space wasted but w/e.
	
	// If i do this approach I need to get a min and max.


