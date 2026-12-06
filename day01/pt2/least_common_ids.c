#include <stdio.h>
#include <stdbool.h>
#define LINELEN 5
#define REWIND fseek(file, 0, SEEK_SET);
#define MAX_FREQ 100
/* prototypes */
int ctoi(char c);
int power(int n, int k);
int get_linecount(FILE* file);
int reconstruct_number(int line[LINELEN], int place);
void fill_ids_by_line(FILE* file, int linecount, int ids_by_line[]);
void print_int_array(int k, int array[k]);
int get_least_index(int k, int unique_freq[k][2], int exceptions[]);
int get_max_index(int k, int unique_freq[k][2], int exceptions[]);
bool contains(int k, int array[k], int n);
int num_of_uniques(int k, int array[k]);
void generate_unique_array(int linecount, int ids_by_line[linecount], int unique_count, int uniques[unique_count]);
void generate_unique_freq_array(int k, int array[k], int uniques[], int freq[]);
void build_freq_array(int k, int array[k], int unique_count, int uniques[unique_count], int freq_array[unique_count]);
void print_freq_graph(int k, int unique_freq[k][2]);
void generate_freqs(int linecount, int ids_by_line[linecount], int unique_count, int uniques[unique_count], int unique_freq[unique_count][2]);

/* 
  So what I think is happening is in the full list, I am marking in a list the unique values, giving them indices that match when i see the first appearance. however i may need to record the last appearance as the index if that makes sense... but it shouln't matter i think.
*/

int main(void){
	FILE* file = fopen("./input.txt", "r"); // load file
	//FILE* file = fopen("./test.txt", "r");
	int linecount = get_linecount(file); // get linecount

	int ids_by_line[linecount];
	fill_ids_by_line(file, linecount, ids_by_line); // build id array

	int unique_count = num_of_uniques(linecount, ids_by_line); // get unique_count

	int uniques[unique_count];
	generate_unique_array(linecount, ids_by_line, unique_count, uniques);
	printf("uniques(%d):", unique_count);
	//print_int_array(unique_count, uniques);
	
	printf("\n");
	int unique_freq[unique_count][2];
	for (int i = 0; i < unique_count; i++) unique_freq[i][1] = 0;

	int freqs_by_id[linecount];
	for (int i = 0; i < linecount; i++) freqs_by_id[i] = 0;
	generate_freqs(linecount, ids_by_line, unique_count, uniques, unique_freq);

	for (int i = 0; i < unique_count; i++) {
		if (!(i%6)) printf("\n");
		printf("%3.3d: %d  ", i, unique_freq[i][0]);
		printf("%d    | ", unique_freq[i][1]);
	}
	
	printf("\n");

	printf("first id: %d\t\t", ids_by_line[0]);
	printf("last id: %d\n", ids_by_line[linecount-1]);
	printf("first unique: %d\t", uniques[0]);
	printf("last unique: %d\n", uniques[unique_count-1]);
	printf("first freq: %d\t", unique_freq[0][1]);
	printf("last freq: %d\n", unique_freq[unique_count-1][1]);
	// print_int_array(linecount, freqs_by_id);

	//print_int_array(linecount, ids_by_line);
	// count up the unique numbers to create a minimal array to hold them. TODO: this is fucked i think..
	// printf("creating uniques array of (unique_count) length: %d\n", unique_count);
	// int freq[unique_count];
	// for (int i = 0; i < unique_count; i++) freq[i] = 0;
	// generate_unique_freq_array(linecount, ids_by_line, uniques, freq);
	
	// count the freq of each number in the original array using the unique as a key
	//build_freq_array(linecount, ids_by_line, unique_count, uniques, freq);
	//printf("freq array");
	//print_int_array(unique_count, freq);
	// TODO: select the top 3 most frequent and show the numbers

	print_freq_graph(unique_count, unique_freq);

	int most_frequent_three[3] = {-1, -1, -1};
	int index1 = get_max_index(unique_count, unique_freq, most_frequent_three);
	int index2 = get_max_index(unique_count, unique_freq, most_frequent_three);
	int index3 = get_max_index(unique_count, unique_freq, most_frequent_three);
	int least_frequent_three[3] = {-1, -1, -1};
	int index4 = get_least_index(unique_count, unique_freq, least_frequent_three);
	int index5 = get_least_index(unique_count, unique_freq, least_frequent_three);
	int index6 = get_least_index(unique_count, unique_freq, least_frequent_three);

	
	printf("most frequent 3 indices: %d %d %d\n", index1, index2, index3);
	printf("freq[indexn] %d %d %d\n", index1, index2, index3);
	printf("most frequent 3 values?: %d %d %d\n", uniques[index1], uniques[index2], uniques[index3]);
	int theanswer = uniques[index1] * uniques[index2] * uniques[index3];
	printf("\n\n\t\t\t THE ANSWER IS....\t\t %d\n", theanswer);
	printf("\n");
	// printf("\n");

	printf("least frequent 3 indices: %d %d %d\n", index4, index5, index6);
	printf("freq[indexn] %d %d %d\n", index4, index5, index6);
	printf("least frequent 3 values?: %d %d %d\n", uniques[index4], uniques[index5], uniques[index6]);
	long theanswer2 = uniques[index4] * uniques[index5] * uniques[index6];
	printf("\n\n\t\t\t THE SECOND ANSWER IS....\t\t %ld\n", theanswer2);
	// //most_frequent_three[0] = get_most_frequent(unique_count, freq, ids_by_line, most_frequent_three);
	// int unique_product = 0;
	// for (int i = 0; i < unique_count; i++){
	// 	unique_product += freq[i];
	// }
	// printf("unique product(should be %d): %d\n", linecount, unique_product);
	// 
	// printf("most frequent array ");
	// print_int_array(3, most_frequent_three);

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

void fill_ids_by_line(FILE* file, int linecount, int ids_by_line[]){
	int col = 0;
	int count = 0;
	int ch;
	
	int line[LINELEN];
	while ((char)(ch = fgetc(file)) != EOF){
		if ((char)ch == '\n' && count < linecount) {
			if(col < 1) break;
			ids_by_line[count] = reconstruct_number(line, col-1);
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

int get_max_index(int k, int unique_freq[k][2], int exceptions[]){
	int max = unique_freq[0][1];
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
			if (unique_freq[i][0] == exceptions[j]) i++;	
		
		printf("i: %d  ",i);
		if (i > k-1 && exception_count > 1) break;
		printf(" %d > %d? ", max, unique_freq[i][1]);
		if(max > unique_freq[i][1]){
 			max = max; 
			// printf("max: %d   ", max);
			// printf("max index: %d   ", i);
		}
		else {
			max = unique_freq[i][1];
			max_index = i;
			value = unique_freq[i][0];
			printf("NEW max: %d   ", unique_freq[i][1]);
			printf("max index: %d   ", i);
			printf("uniques[i]: %d", unique_freq[i][0]);
			printf("value: %d", value);
		}
		printf("\n");
	}
	exceptions[exception_count]= value;
	for(j = 0; j < 3; j++) printf("%d ", exceptions[j]);
	printf("\n");
	return max_index;
}

int get_least_index(int k, int unique_freq[k][2], int exceptions[]){
	int min = unique_freq[0][1];
	int value = 0, min_index, i = 0, j = 0, exception_count = 0, skip = 0;

	for(int d = 0; d < 3; d++)
		if (exceptions[d] != -1) exception_count++;

	for(i = 0; i < k; i++) {
		//skip = 0;
		for(j = 0; j < 3; j++) // for every exception
			if (unique_freq[i][0] == exceptions[j]) i++;
			// if (exception_count == 0) break;
			// if(uniques[i] == exceptions[j]){
			// 	skip = 1; // if exception, set skip flag
			// 	printf("exception!\n");
			// }
		
			// if i'm going by every element in the original loop, i shouldn't need to update i anywhere else
			// if i need i to advance, I should break or continue. but i'm in another loop, so maybe I just need to set
			// a flag in the i loop that if a certain flag is set
		// if (skip) continue; // skip to next digit
		printf("i: %d  ",i);
		//if (exception_count > 0) printf("is ok. ");
		if (i > k-1 && exception_count > 1) break; // if out of bounds break out
		printf("%d < %d? ", min, unique_freq[i][1]);
		if(min < unique_freq[i][1]){
 			min = min; 
			// i may need to set exception from here too
			
			// printf("min stays %d   ", min);
			// printf("min index stays %d   ", min_index);
		}
		else {
			min = unique_freq[i][1];
			min_index = i;
			value = unique_freq[i][0];
			printf("NEW min is %d  ", unique_freq[i][1]);
			printf("min index: %d  ", i);
			printf("uniques[i]: %d", unique_freq[i][0]);
			printf("least freq val is %d", value);
		}
		printf("\n");
	}
	exceptions[exception_count] = value;
	for(j = 0; j < 3; j++) printf("%d ", exceptions[j]);
	printf("\n");
	return min_index;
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

void generate_freqs(int linecount, int ids[linecount], int unique_count, int uniques[unique_count], int unique_freq[unique_count][2]){
	int seen[linecount];
	int count = 0; /// maybe make 1
	for (int i = 0; i < linecount; i++){
		for (int j = 0; j < unique_count; j++){
			if(ids[i] == uniques[j]){
				unique_freq[j][0] = uniques[j];
				unique_freq[j][1]++;
			}
		}
			/* 
			The ids themselves cannot be indices as they could be anything and for any range. like 500,000-5,000,000. what would i do then.
			To get the frequency of theoretical numbers from 500k to 5 mil, i necessarily need to record the indices of
			unique digits, just as I was doing before. These unique digit appearances then act as indices to the full array.

			So the full thing is.
			Take the full array -> Extract uniques -> Go along full array, adding to a unique sized array every time that unique digit is encountered
			-> Then in a SEPARATE step, go through the full array, check the entire unique array, add to a unique sized frequency array
			-> Go along the full array, and check the digit against the unique array, and on a match use that index on the frequency array to look up the frequency of that id. or something.
			*/
			
	}
}

void generate_unique_array(int linecount, int ids[linecount], int unique_count, int uniques[unique_count]){
	uniques[0] = ids[0]; // Obviously the first element is unique
	int seen = 0;
	int count = 1;

	for (int i = 0; i < linecount; i++){ // for every id // this is fine. i is fine.
		for (int j = 0; j < count; j++){ // for every count
			// printf("i is %d j is %d. Has %d been seen? I've seen %d ", i, j, ids[i], uniques[j]);
			if (ids[i] == uniques[j]) { // if id is unique. aka if it hasn't been seen
				//printf("Seen");
				seen = 1;
			} else {
				// printf("Unseen so far..\n");
			}
		}
		if (!seen) {
			if (!(count%5)) printf("\n");
			printf("New unique %d found!  ", ids[i]);
			uniques[count] = ids[i]; // set that unique to the id. This may overrun?
			count++;
		}
		seen = 0;
	}
	printf("\n");
}

void generate_unique_freq_array(int k, int array[k], int uniques[], int freq[]){
	int count = 0;
	//uniques[0] = array[0];
	// if for the full array
	for (int full_array_index = 0; full_array_index < k; full_array_index++){
		//if it hasn't been seen
		if (!contains(count+1, uniques, array[full_array_index])){ 
			if (!(count % 9)) printf("\n"); // line formatter
			// unique index, original index, original value
			printf("(%d)%d: %d  ", count, full_array_index, array[full_array_index]);
			// set the unique array at the unique count to the id -- phrased a bit odd
			uniques[count] = array[full_array_index];
			// set the frequency array at the uniques index to the uniques index (to recall it later)
			freq[count] = count;
			// increase the unique count
			count++;
		} else {
				
		}
	}
	printf("\n");
}
void build_freq_array(int k, int array[k], int unique_count, int uniques[unique_count], int freq_array[unique_count]){
	for(int i = 0; i < unique_count; i++)
		for (int j = 0; j < k; j++)
			if (uniques[i] == array[j]) freq_array[i]++;
}

void print_freq_graph(int k, int unique_freq[k][2]){
	for(int i = 0; i < k; i++){
		printf("%d: ", i);
		for (int j = 0; j < unique_freq[i][1]; j++){
			printf("%d ", unique_freq[i][0]);

		}
		printf("\n");
	}
}

void print_int_array(int k, int array[k]){
	for (int i = 0; i < k; i++) {
		if (!(i%14)) printf("\n");
		printf("%3.3d:%d ", i, array[i]);
	}
	printf("\n");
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
	
