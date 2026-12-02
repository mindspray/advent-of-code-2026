#include <stdio.h>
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

// reconstrut_number( { 1, 2, 3 , NULL }, 2)
int reconstruct_number(int line[LINELEN], int place){
	int result = 0;
	int placeholder = place;
	while(place){
		// printf("place: %d\n", place);
		// printf("%d * %d\n", power(10, place), line[placeholder-place]);
		result += power(10, place) * line[placeholder-place];
		place--;
	}
	result += line[placeholder];
	return result;
}

int main(void){
	FILE* file = fopen("./test.txt", "r");
	char ch;
	char c;
	int linecount = 0;
	while ((char)(c = fgetc(file)) != EOF){
		if ((char)c == '\n') {
			linecount++;
		}
	}
	
	fseek(file, 0, SEEK_SET);

	// I have severely misunderstood this. I am creating frequency[linecount] but if i have
	// two lines, 123 and 456, i don't need 2 spaces, I need 456-123 spaces, and then index those numbers i see.
	// terrible approach but i can't think of anything better at the moment. huge empty space wasted but w/e.

	printf("linecount: %d\n", linecount);
	int frequency[linecount];
	for (int i = 0; i < linecount; i++){
		frequency[i] = 0;
	}

	int col = 0;
	int count = 0;
	while ((char)(ch = fgetc(file)) != EOF){
		int line[LINELEN];
		int theint;
		int most_frequent_three[3] = {0};
		if (col  == 0 && count == 0) printf("i:%c\n", (char)ch);
		if ((char)ch == '\n') {
			//reconstruct numbers
			int reconstruct = reconstruct_number(line, col-1);
			printf("%d: %d", count, reconstruct);
			printf("\n");
			frequency[reconstruct]++;
			reconstruct = 0;
			count++;
			col = 0;
			for(int i = 0; i < LINELEN; i++) line[i] = 0;
		} else {
			theint = ctoi(ch);
			line[col] = theint;
			col++;
			//printf("%c",(char)ch);
			// printf("%d", theint);
		}
	}
	// frequency = { 0, 0, 0, 0, 1, 2, 1, 0, 0, 4, 0, 2, 1, 0, 1, 4, 0 }
	for(int i = 0; i < linecount; i++){
		printf("f(%d): %d ", i, frequency[i]);
		if (frequency[i] < 1) continue;
	}
	printf("\n");
	fclose(file);
	return 0;
}

