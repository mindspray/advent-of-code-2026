#include <stdio.h>
#define ROOT 141
#define MAX_COORDS_PER_LINE 35

typedef enum { FALSE, TRUE } Bool;

void print_map(int map[ROOT][ROOT]);
Bool check_square(int coords[ROOT*ROOT][2]);

int main(void){
	FILE* file = fopen("./input.txt", "r");
	int c;
	int linecount = 0;
	int charcount = 0;
	int map[ROOT][ROOT] = {0};
	int i = 0;
	int j = 0;
	int coords[ROOT*ROOT][2];
	int coordpair = 0;
	/* unused so far*/
	int sidecount = 0;
	int squarecount = 0;
	
	while((char)(c = fgetc(file)) != EOF){
		if(c == '\n') {
			linecount++;
			charcount = 0;
			continue;
		}
		map[linecount][charcount] = c;
		charcount++;
	}
	fseek(file, 0, SEEK_SET);
	printf("linecount: %d\n", linecount);
	print_map(map);
	
	for(i = 0; i < ROOT; i++) /* per line */
		for(j = 0; j < ROOT; j++){ /* per char */
			if(map[i][j] == '#'){
				coords[coordpair][0] = j; /* x */
				coords[coordpair][1] = i; /* y */
				coordpair++;
			}
		}
	
	for(i = 0; i < coordpair; i++){
		printf("|%d,%d", coords[i][0], coords[i][1]);
		if((coords[i][1] != coords[i+1][1])) printf("|\n");
	}
	
	for(i = 0; i < coordpair; i++){
		if((coords[i][1] != coords[i+1][1])) continue;
		/* if( */
	}



	fclose(file);
}

/* 	Alright, let's mentally figure out what the x,y math will look like.
		Given I land on a square's top-left corner, let's go from there. Let's start right.
		From x,y the next # to the right will be at x+?,y
		From x+?,y the next # to the bottom will be at x+?,y+?
		From x+?,y+? the next # to the left will be at x,y+?
		If all this is true we have a square.
	
		ok that's all well and good, but that test needs to be run from current element til the end of line times by end of file times
		PER character. I think that might be an insane amount?
		What if I get coords of all #'s then do some mathing. Awful sterile solution though. Lemme think about it.
		ok I got the coords. now i actually think I need the differences between points.
		once I have those, . no, I need to eliminate a current position from probability when it fails one of the equal side checks

*/

Bool check_square(int coords[MAX_COORDS_PER_LINE][2]){
	int i = 0;
	int j = 0;
	int top_side;
	int left_side;
	
	/* int bottom_side = coords */
	
	for (i = 0; i < ROOT*ROOT; i++){
		if ((coords[i][1] != coords[i+1][1])) continue;
		for (j = 0; j < ROOT; j++){ /* This should use a much more limited range, the count from the above conditional. maybe while*/
			top_side = coords[i+j][0]-coords[i][0];
			left_side = coords[i+j][1]-coords[i][1];	
		}
	}
	
	return FALSE;
}

void print_map(int map[ROOT][ROOT]){
	int i, j;
	for(i = 0; i < ROOT; i++){
		printf("%3d:", i);
		for(j = 0; j < ROOT; j++)
			printf("%c", map[i][j]);
		printf("\n");
		if (map[i][j] == 0) break;
	}
}

