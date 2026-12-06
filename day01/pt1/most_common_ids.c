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
int get_max_index(int k, int array[k], int uniques[k], int exceptions[]);
bool contains(int k, int array[k], int n);
int num_of_uniques(int k, int array[k]);
void generate_unique_array(int k, int array[k], int unique_count, int uniques[unique_count]);
void build_frequency_array(int k, int array[k], int unique_count, int uniques[unique_count], int freq_array[unique_count]);

int main(void){
	// Load file and get linecount
	//FILE* file = fopen("./input.txt", "r");
	FILE* file = fopen("./input.txt", "r");
	int linecount = get_linecount(file);

	// Create an array of each line and fill it
	int linenums_array[linecount];
	fill_linenums_array(file, linecount, linenums_array);
	print_int_array(linecount, linenums_array);
	// count up the unique numbers to create a minimal array to hold them. TODO: this is fucked i think..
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
	int index1 = get_max_index(unique_count, frequency, uniques, most_frequent_three);
	int index2 = get_max_index(unique_count, frequency, uniques, most_frequent_three);
	int index3 = get_max_index(unique_count, frequency, uniques, most_frequent_three);
	
	printf("most frequent 3 indices: %d %d %d\n", index1, index2, index3);
	printf("frequency[indexn] %d %d %d\n", index1, index2, index3);
	printf("most frequent 3 values?: %d %d %d\n", uniques[index1], uniques[index2], uniques[index3]);
	int theanswer = uniques[index1] * uniques[index2] * uniques[index3];
	printf("\n\n\t\t\t THE ANSWER IS....\t\t %d\n", theanswer);
	//most_frequent_three[0] = get_most_frequent(unique_count, frequency, linenums_array, most_frequent_three);
	int unique_product = 0;
	for (int i = 0; i < unique_count; i++){
		unique_product += frequency[i];
	}
	printf("unique product(should be %d): %d\n", linecount, unique_product);
	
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
	for (int i = 0; i < k; i++) {
		if (!(i%18)) printf("\n");
		printf("%3.3d:%d ", i, array[i]);
	}
	printf("\n");
}

int get_max_index(int k, int array[k], int uniques[k], int exceptions[]){
	int max = 0;
	int value = 0;
	int max_index;
	int i = 0;
	int j = 0;
	int exception_count = 0;

	for(int d = 0; d < 3; d++)
		if (exceptions[d] != -1) exception_count++;

	for(i = 0; i < k; i++) {
		for(j = 0; j < 3; j++)
			// TODO: Maybe see if ths is needlessly incrementing i at the end (prob is)
			if (uniques[i] == exceptions[j]) i++;	
		
		if (i > k-1 && exception_count > 1) break;
		printf(" %d > %d? ", max, array[i]);
		if(max > array[i]){
 			max = max; 
			printf("max: %d   ", max);
			printf("max index: %d   ", i);
		}
		else {
			max = array[i];
			max_index = i;
			value = uniques[i];
			printf("max: %d   ", array[i]);
			printf("max index: %d   ", i);
			printf("uniques[i]: %d", uniques[i]);
			printf("value: %d\n", value);
		}
		printf("\n");
	}
	exceptions[exception_count]= value;
	for(j = 0; j < 3; j++) printf("%d ", exceptions[j]);
	printf("\n");
	return max_index;
}


bool contains(int k, int array[k], int n){
	for (int i = 0; i < k; i++)
		if (array[i] == n) return true;
	return false;
}

int num_of_uniques(int k, int array[k]){
	int seen[k];
	int count = 1;
	seen[0] = array[0];
	for (int i = 1; i < k; i++){ // for the 1st to last element of original
		if (!contains(k, seen, array[i])){ // if haven't seen original[i]
			// by using i, elements are scattered by index where they were seen.
			// by using seen[count], it front loads the array
			seen[count] = array[i];
			count++;
		}
	}
	return count;
}

void generate_unique_array(int k, int array[k], int unique_count, int uniques[unique_count]){
	int count = 1;
	uniques[0] = array[0];
	for (int i = 1; i < k; i++){
		if (!contains(unique_count, uniques, array[i])){
			uniques[count] = array[i];
			count++;
		}
		
	}
	
}

void build_frequency_array(int k, int array[k], int unique_count, int uniques[unique_count], int freq_array[unique_count]){
	for(int i = 0; i < unique_count; i++)
		for (int j = 0; j < k; j++)
			if (uniques[i] == array[j]) freq_array[i]++;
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
	
