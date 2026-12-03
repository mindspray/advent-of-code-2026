#include <stdio.h>
#include <stdbool.h>
#define LINELEN 5
#define REWIND fseek(file, 0, SEEK_SET);
/* prototypes */
int ctoi(char c);
int power(int n, int k);
int get_linecount(FILE* file);
int reconstruct_number(int line[LINELEN], int place);
void fill_linenums_array(FILE* file, int linecount, int linenums_array[]);
void print_int_array(int k, int array[k]);
int get_min(int k, int array[k]);
int get_max(int k, int array[k]);
int get_max_index(int k, int array[k], int exceptions[]);
bool contains(int k, int array[k], int n);
int num_of_uniques(int k, int array[k]);
int get_highest_val_position(int range, int frequency[range]);
void generate_unique_array(int k, int array[k], int unique_count, int uniques[unique_count]);
void build_frequency_array(int k, int array[k], int unique_count, int uniques[unique_count], int freq_array[unique_count]);
// int get_most_frequent(int unique_count, int frequency[unique_count], int linenums_array[]);

int main(void){
	// Load file and get linecount
	FILE* file = fopen("./input.txt", "r");
	int linecount = get_linecount(file);
	printf("linecount: %d\n", linecount);
	// Create an array of each line and fill it
	int linenums_array[linecount];
	fill_linenums_array(file, linecount, linenums_array);
	printf("linenums array ");
	print_int_array(linecount, linenums_array);
	// count up the unique numbers to create a minimal array to hold them
	int unique_count = num_of_uniques(linecount, linenums_array);
	printf("creating uniques array of (unique_count) length: %d\n", unique_count);
	int uniques[unique_count];
	generate_unique_array(linecount, linenums_array, unique_count, uniques);
	printf("uniques(%d):\n", unique_count);
	print_int_array(unique_count, uniques);
	// count the frequency of each number in the original array using the unique as a key
	int frequency[unique_count];
	for (int i = 0; i < unique_count; i++) frequency[i] = 0;
	build_frequency_array(linecount, linenums_array, unique_count, uniques, frequency);
	printf("frequency array");
	print_int_array(unique_count, frequency);
	// TODO: select the top 3 most frequent and show the numbers
	int most_frequent_three[3] = {-1, -1, -1};
	get_max_index(unique_count, frequency, most_frequent_three);
	//most_frequent_three[0] = get_most_frequent(unique_count, frequency, linenums_array, most_frequent_three);
	
	printf("most frequent array ");
	print_int_array(3, most_frequent_three);

	printf("\n\n");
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

void fill_linenums_array(FILE* file, int linecount, int linenums_array[]){
	int col = 0;
	int count = 0;
	int ch;
	
	int line[LINELEN];
	while ((char)(ch = fgetc(file)) != EOF){
		if ((char)ch == '\n' && count < linecount) {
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
	REWIND
}

void print_int_array(int k, int array[k]){
	printf("{ ");
	for (int i = 0; i < k; i++) printf("%d:%d ", i, array[i]);
	printf(" }\n\n");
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

int get_max_index(int k, int array[k], int exceptions[]){
	
	int max = 0;
	int i = 0;
	int j = 0;
	//for(j = 0; j < 3; j++){
		for(i = 0; i < k; i++) {
			//if(exceptions[j] == -1) break;
			if(j == 0) max = (max > array[i]) ? max : array[i];
			if(j > 0 && array[i] != exceptions[j-1]) {
				// i need to set
				max = (max > array[i]) ? max : array[i];
			} else {
				continue;
			}
		}
		exceptions[j]= max;
		printf("set exception[%d] = %d\n", j, max);
	//}
	return i;
}

bool contains(int k, int array[k], int n){
	for (int i = 0; i < k; i++)
		if (array[i] == n) return true;
	return false;
}

int num_of_uniques(int k, int array[k]){
	int seen[k]; // create seen, empty size of original array
	int count = 1; 
	seen[0] = array[0]; // set 0th seen to 0th original
	for (int i = 1; i < k; i++){ // for the 1st to last element of original
		//printf("i vs count: %d vs %d. About to check %d ", i, count, array[i]);
		if (!contains(k, seen, array[i])){ //if original[i] isn't in seen
			// if (!(i % 4)) printf("\n");
			//printf("found unique %d\n", array[i]);
			// by using i, elements are scattered by index where they were seen.
			// by using seen[count], it front loads the array
			seen[count] = array[i];
			count++;
		} else {
			//printf("dupe(%d), not adding to count.\n", array[i]);
		}
	}
	printf("\n\n");
	printf("seen in num_of_uniques ");
	// print_int_array(k-(k-count), seen); // use if seen[count]
	print_int_array(count, seen);
	return count;
}

// params: olen | original array | ulen | empty unique array
void generate_unique_array(int k, int array[k], int unique_count, int uniques[unique_count]){
	int count = 1;
	// set zeroth element of uniques to zeroth element of original
	uniques[0] = array[0];
	// i = original element times
	for (int i = 1; i < k; i++){
		//printf("i vs ct: %d vs %d. checking %d ", i, count, array[i]);
		if (!contains(unique_count, uniques, array[i])){
			//printf("found unique %d\n", array[i]);
			uniques[count] = array[i];
			count++;
		} else {
			//printf("dupe(%d), not adding to count.\n", array[i]);
		}
		//printf("\n");
		
	}
	
}

// something is wrong with this
void build_frequency_array(int k, int array[k], int unique_count, int uniques[unique_count], int freq_array[unique_count]){
	/* for the unique array first digit, check against every element of full array.
		when match found, increment that i in freq_array[i];
	*/
	printf("uniques: %d full: %d\n", unique_count, k);
	printf("first check unique[0] %d vs %d array[0]\n", uniques[0], array[0]);
	printf("first check unique[1] %d vs %d array[1]\n", uniques[1], array[1]);
	printf("first check unique[2] %d vs %d array[2]\n", uniques[2], array[2]);
	for(int i = 0; i < unique_count; i++){
		for (int j = 0; j < k; j++){
			//if (!(j % 3)) printf("\n");
			// printf("checking %d == %d  ", uniques[i], array[j]);
			if (uniques[i] == array[j]) freq_array[i]++;
		}
		//printf("\n\nOnto the next number!\n\n");
		//freq_array[array[i]]++;
	}
}

//int get_most_frequent(int unique_count, int frequency[unique_count], int linenums_array[], int seen[]){
//	int max_index = 0;
//	max_index = get_max_index(unique_count, frequency);
//	return linenums_array[max_index];
//	
//	// for (int i = 0; i < unique_count; i++){
//	// 	for (int j = 0; j < linecount; j++){
//	// 	}
//	// }
//}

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
	REWIND;
	return linecount-1;
}
	
