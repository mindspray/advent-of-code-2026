#include <stdio.h>
#define ROOT 141
#define MAX_COORDS_PER_LINE 35

typedef enum { FALSE, TRUE } Bool;

void create_nodes_and_edges(int linecount, int map[ROOT][ROOT], int nodes[ROOT][MAX_COORDS_PER_LINE], int edges[ROOT][MAX_COORDS_PER_LINE]);
void print_nodes_and_edges(int linecount, int nodes[ROOT][MAX_COORDS_PER_LINE], int edges[ROOT][MAX_COORDS_PER_LINE]);
int build_map_and_get_linecount(FILE* file, int map[ROOT][ROOT]);
void print_map(int map[ROOT][ROOT]);
Bool check_square(int coords[ROOT*ROOT][2]);

int main(void){
	FILE* file = fopen("./test.txt", "r");
	int linecount = 0;
	int map[ROOT][ROOT] = {0};
	int i = 0, j = 0, k = 0;
	int x = 0, y = 0;
	int nodes[ROOT][MAX_COORDS_PER_LINE];
	int edges[ROOT][MAX_COORDS_PER_LINE];
	int squarecount = 0;
	int top_xcoord = 0;
	int top_xcoord_caboose = 0;
	int bottom_xcoord = 0;
	int bottom_xcoord_caboose = 0;
	int top_segment = 0;
	int bottom_segment = 0;
	int top_start = 0;
	int top_end = 0;
	int bottom_start = 0;
	int bottom_end = 0;

	linecount = build_map_and_get_linecount(file, map);
	printf("linecount: %d\n", linecount);
	print_map(map);

	create_nodes_and_edges(linecount, map, nodes, edges);
	print_nodes_and_edges(linecount, nodes, edges);

	for(y = 0; y < linecount-1; y++){ /* Last line has no possible squares so don't test*/
		top_xcoord = 0;
	 	printf("y%d ",y); 
		for(top_xcoord = nodes[y][0]; top_xcoord < MAX_COORDS_PER_LINE; top_xcoord++){
			/*printf("top_xcoord %d\n", top_xcoord);*/
			if(edges[y][top_xcoord] < 1) break; /* reached end of line for pairs */
			top_segment = 0;
			bottom_segment = 0;
			top_xcoord_caboose = top_xcoord;
			bottom_xcoord = 0;
			bottom_xcoord_caboose = 0;
			
			for(top_xcoord_caboose = top_xcoord; top_xcoord_caboose < MAX_COORDS_PER_LINE; top_xcoord_caboose++){
				printf("top x%d edge %d end seg %d \n", top_xcoord,edges[y][top_xcoord_caboose], top_xcoord_caboose);
				printf("bottom x%d edge %d end seg %d\n", bottom_xcoord, edges[y+top_segment][bottom_xcoord], bottom_xcoord_caboose);
				if(edges[y][top_xcoord] < 1) break; /* reached end of line for pairs */
				if(edges[y][top_xcoord_caboose] < 1) break; /* this doesn't need to break as the */
				top_start = nodes[y][top_xcoord];
				top_segment += edges[y][top_xcoord_caboose]; /* why is ths not 4 on the 2nd pass */
				printf("%d", top_start);
				printf("<%d>", top_segment);
				top_end = nodes[y][top_xcoord_caboose+1];
				printf("%d\n\n", top_end);
				/*ugh. bottom_start traverses x not by real x coordinate but by pairs that happen to be in that line. complicates things.
					I cannot use the current top xcoord to simply check down that vertical, as my marker for that horizontal x position is
					the number of the pair. i need to like loop through each bottom_start, incrementing it until it's node value is at or past
					the top x. this sucks. */
				bottom_start = nodes[y+top_segment][bottom_xcoord];
				printf("nodes[%d + %d][%d] = %d",y, top_segment, top_xcoord, bottom_start);
				bottom_segment += edges[y+top_segment][bottom_xcoord_caboose];
				printf("<%d>", bottom_segment);
				bottom_end = nodes[y+top_segment][bottom_xcoord_caboose+1];
				printf("%d\n\n", bottom_end);
				if (top_start != bottom_start /*|| !bottom_segment*/) break;
				
				printf("testing if top segment > bottom segment %d > %d\n", top_segment, bottom_segment);
				if (top_segment > bottom_segment){
					printf("it is\n");
					while(bottom_end < top_end && !(edges[y+top_segment][bottom_xcoord_caboose] <= 0)){ /* maybe  need to do top_segment vs bottom_segment */
						if(edges[y][bottom_xcoord] < 1) break; /* reached end of line for pairs */
						bottom_segment+=edges[y+top_segment][++bottom_xcoord_caboose];
						printf("bottom segment is now %d\n", bottom_segment);
					}
					if(top_segment==bottom_segment){
						squarecount++;
						printf("SquarE!! %d\n", squarecount);
					}
				} else {
					while(top_end < bottom_end && !(edges[y][top_xcoord_caboose] <= 0)){ /* maybe  need to do top_segment vs bottom_segment */
						if(edges[y][top_xcoord] < 1) break; /* reached end of line for pairs */
						top_segment+=edges[y][top_xcoord_caboose++];
						printf("top segment is now %d\n", top_segment);
					}
					if(bottom_segment==top_segment){
						squarecount++;
						printf("SquarE!! %d\n", squarecount);
					}
					/* add together top segments and see if ending x matches bottom edge's end */
				}
				/*
				printf("\n");
				printf("Testing if top segment start matches bottom segment start aka %d == %d \n", nodes[y][top_xcoord], nodes[y+segment][bottom_xcoord]);
				if(nodes[y][xcoord] == nodes[y+bottom_segment][xcoord]){ 
					printf("segment: %d ", segment);
					printf("\n");
					printf("Testing if nodes[y][xcoord+1] == nodes[y+segment][xcoord_caboose+1] aka %d == %d \n", nodes[y][xcoord+1], nodes[y+segment][xcoord_caboose+1]);
					if (nodes[y][xcoord+1] == nodes[y+segment][xcoord_caboose+1]){ 
						printf("\n\n\t Line %d has a square of segment size %d. surely at x %d..\n\n\n", y, segment, nodes[y][xcoord]);
						squarecount++;
					}
				}
				*/
			
			}
			/*printf("\n");*/
		}
		printf("\n");
		/*for (i = 0; i < linecount; i++){
			if(i == y) continue;*/
			/* the edges need to be combind to be tested*/
			/* printf("xcoord:%d y:%d i:%d Big test! nodes x's: %d == %d y-diff vs top edge:%d == %d y diff vs  bottom edge: %d == %d\n", xcoord, y, i, nodes[y][xcoord], nodes[y+i][xcoord], edges[y][xcoord], ((y+i)-y), edges[y+i][xcoord], ((y+i)-y)); */
			/*if(nodes[y][xcoord] == nodes[y+i][xcoord]){
				printf("%d & %d: x's match\n", y, y+i);
				if((nodes[y][xcoord] == nodes[y+i][xcoord]) && (edges[y][xcoord] == ((y+i)-y) && edges[y+i][xcoord] == ((y+i)-y))){ */
				/* y coords b/w left #'s match. need to make sure x edge length matches y straddle */
					/*printf("square found!\n");
					squarecount++;
				}
			}
			printf("completed an i pass\n");
		}*/
	/*
	for(xcoord = 0; xcoord < MAX_COORDS_PER_LINE; xcoord++){
		if(edges[y][xcoord]>0){
			for (j = 0; j < MAX_COORDS_PER_LINE; j++){
				if (edges[y][xcoord] == edges[y+edges[y][xcoord]][j]){
					if(
				}
			}
			printf("%3d-%3d->%3d  ", nodes[y][xcoord], edges[y][xcoord], nodes[y][xcoord+1]);
		}
	}
	*/
	}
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

void create_nodes_and_edges(int linecount, int map[ROOT][ROOT], int nodes[ROOT][MAX_COORDS_PER_LINE], int edges[ROOT][MAX_COORDS_PER_LINE]){
	/* create coordinate xcoord array: coords { {j, i}, {j, i}, {j, i} } */
	int pairs_per_line = 0;
	int x, y;
	for(y = 0; y < linecount; y++){ /* per line */
		pairs_per_line = 0;
		for(x = 0; x < linecount; x++){ /* per char */
			if(map[y][x] == '#'){
				nodes[y][pairs_per_line] = x; 
				if(pairs_per_line) edges[y][pairs_per_line-1] = x-nodes[y][pairs_per_line-1];
				pairs_per_line++;
			}
		}
	}
}

void print_nodes_and_edges(int linecount, int nodes[ROOT][MAX_COORDS_PER_LINE], int edges[ROOT][MAX_COORDS_PER_LINE]){
	int y;
	int xcoord;
	for(y = 0; y < linecount; y++){
		if(y) printf("\n");
		printf("%d: ",y);
		for(xcoord = 0; xcoord < MAX_COORDS_PER_LINE; xcoord++){
			if(edges[y][xcoord]>0) printf("%3d-%3d->%3d  ", nodes[y][xcoord], edges[y][xcoord], nodes[y][xcoord+1]);
		}
	}
	printf("\n\n");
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

