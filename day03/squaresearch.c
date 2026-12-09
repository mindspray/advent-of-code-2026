#include <stdio.h>
#define ROOT 141
#define MAX_COORDS_PER_LINE 35

typedef enum { FALSE, TRUE } Bool;

int build_map_and_get_linecount(FILE* file, int map[ROOT][ROOT]);
void print_map(int map[ROOT][ROOT]);
Bool check_square(int coords[ROOT*ROOT][2]);

int main(void){
	FILE* file = fopen("./test.txt", "r");
	int linecount = 0;
	int lc = 0;
	int map[ROOT][ROOT] = {0};
	int y = 0;
	int i = 0;
	int j = 0;
	int x = 0;
	int pairs_per_line = 0;
	int nodes[ROOT][MAX_COORDS_PER_LINE];
	int edges[ROOT][MAX_COORDS_PER_LINE];
	int total_pairs = 0;
	int sidecount = 0;
	int squarecount = 0;
	int pair;
	int pair2;
	int segment = 0;

	linecount = build_map_and_get_linecount(file, map);
	printf("linecount: %d\n", linecount);
	print_map(map);

	/* create coordinate pair array: coords { {j, i}, {j, i}, {j, i} } */
	for(y = 0; y < linecount; y++){ /* per line */
		pairs_per_line = 0;
		for(x = 0; x < linecount; x++){ /* per char */
			if(map[y][x] == '#'){
				nodes[y][pairs_per_line] = x; 
				if(pairs_per_line) edges[y][pairs_per_line-1] = x-nodes[y][pairs_per_line-1];
				total_pairs++;
				pairs_per_line++;
			}
		}
		edges[y][pairs_per_line-1] = -pairs_per_line;
	}

	for(y = 0; y < linecount; y++){
		if(y) printf("\n");
		printf("%d: ",y);
		for(pair = 0; pair < MAX_COORDS_PER_LINE; pair++){
			if(edges[y][pair]>0) printf("%3d-%3d->%3d  ", nodes[y][pair], edges[y][pair], nodes[y][pair+1]);
		}
	}

	printf("\n");	

	/* something is weird about edges.  i thnk i'm only recording horizontal ones. Yes, and I guess my thinking is i can then test by vertical, and if that vertical length i'm testing, i check the edge for length equality to that y on both top and bottom. yah makes sense. */

/*     edge 
i	0:#.###  
  	1:.##.#
  	2:##.##
  	3:.#.#.
y  	4:.##.#

	
	0:#...#
  	1:.....
  	2:..#.#
  	3:.....
  	4:#.#.#
*/
	/* maybe put a coords per line sized for loop here rather than inside */
	squarecount = 0;
	/*for(pair = 0; pair < MAX_COORDS_PER_LINE; pair++){ */
	for(y = 0; y < linecount; y++){
		pair = 0;
		if(edges[y][pair] < 1) continue;
	 	printf("%d: ",y); 
		for(pair = 0; pair < MAX_COORDS_PER_LINE; pair++){
			if(edges[y][pair] < 1) break; /* reached end of line for pairs */
				printf("%d vertical has #'s ", nodes[y][pair]);
				segment = 0;
				pair2 = 0;
				for(pair2 = pair; pair2 < MAX_COORDS_PER_LINE; pair2++){
					if(edges[y][pair2] < 1) break;
					segment += edges[y][pair2];
					if(nodes[y][pair] == nodes[y+segment][pair]){ /* if start (x's) of the edge line up*/
					/*printf("edge: %d ", edges[y][pair2]);*/
					printf("segment: %d ", segment);
					if (nodes[y][pair2+1] == nodes[y+segment][pair2+1]){ 
						printf("\n\n\t Line %d has a square of segment size %d. surely at x %d..\n\n\n", y, segment, nodes[y][pair]);
						squarecount++;
					} /* really not sure what should be pair/pair2 */
				}
			
			}
			/*printf("\n");*/
		}
		printf("\n");
		/*for (i = 0; i < linecount; i++){
			if(i == y) continue;*/
			/* the edges need to be combind to be tested*/
			/* printf("pair:%d y:%d i:%d Big test! nodes x's: %d == %d y-diff vs top edge:%d == %d y diff vs  bottom edge: %d == %d\n", pair, y, i, nodes[y][pair], nodes[y+i][pair], edges[y][pair], ((y+i)-y), edges[y+i][pair], ((y+i)-y)); */
			/*if(nodes[y][pair] == nodes[y+i][pair]){
				printf("%d & %d: x's match\n", y, y+i);
				if((nodes[y][pair] == nodes[y+i][pair]) && (edges[y][pair] == ((y+i)-y) && edges[y+i][pair] == ((y+i)-y))){ */
				/* y coords b/w left #'s match. need to make sure x edge length matches y straddle */
					/*printf("square found!\n");
					squarecount++;
				}
			}
			printf("completed an i pass\n");
		}*/
	/*
	for(pair = 0; pair < MAX_COORDS_PER_LINE; pair++){
		if(edges[y][pair]>0){
			for (j = 0; j < MAX_COORDS_PER_LINE; j++){
				if (edges[y][pair] == edges[y+edges[y][pair]][j]){
					if(
				}
			}
			printf("%3d-%3d->%3d  ", nodes[y][pair], edges[y][pair], nodes[y][pair+1]);
		}
	}
	*/
	}
	printf("completed an x pass\n");
	/*}*/
	printf("squares: %d\n", squarecount);

	/* I think I can horizontally test using a for loop until i s. no.
		Regardless, i can vertically test by taking the difference between the further x and the current x, and seeing if .. noi don't have
		a way of traversing down given it's a single dimension array of varying "row" length. i need a better way to deal with coords
	*/

	/*
	lc = linecount;
	for(i = 0; i < total_pairs; i++){
		if((coords[i][1] != coords[i-1][1]) || !i) printf("total_pairs %d %d: ", linecount-(lc---1), i);
		printf("|%d,%d", coords[i][0], coords[i][1]);
		if((coords[i][1] != coords[i+1][1])) printf("|\n");
	}

	for(i = 0; i < total_pairs; i++){
		if((coords[i][1] != coords[i+1][1])) continue;
	}

	for (i = 0; i < ROOT; i++){
		for (j = 0; j < MAX_COORDS_PER_LINE; j++){
			if(edges[i][j] >= 0) {printf("%d ", edges[i][j]);}
			else continue;
		}
	}
	*/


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

int build_map_and_get_linecount(FILE* file, int map[ROOT][ROOT]){
	int ch;
	int linecount = 0;
	int charcount = 0;
	while((char)(ch = fgetc(file)) != EOF){
		if(ch == '\n') {
			linecount++;
			charcount = 0;
			continue;
		}
		map[linecount][charcount] = ch;
		charcount++;
	}
	fseek(file, 0, SEEK_SET);
	return linecount;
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

