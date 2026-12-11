#include <stdio.h>
#define ROOT 141
#define LINEMAX 35

typedef enum { FALSE, TRUE } Bool;

void create_nodes_and_edges(int linecount, int map[ROOT][ROOT], int nodes[ROOT][LINEMAX], int edges[ROOT][LINEMAX]);
void print_nodes_and_edges(int linecount, int nodes[ROOT][LINEMAX], int edges[ROOT][LINEMAX]);
int build_map_and_get_linecount(FILE* file, int map[ROOT][ROOT]);
void print_map(int map[ROOT][ROOT]);
Bool check_square(int coords[ROOT*ROOT][2]);

int main(void){
	FILE* file = fopen("./test.txt", "r");
	int linecount = 0;
	int map[ROOT][ROOT] = {0};
	int i = 0, j = 0, k = 0;
	int x = 0, y = 0;
	int nodes[ROOT][LINEMAX];
	int edges[ROOT][LINEMAX];
	int squarecount = 0;
	int start = 0;
	int end = 0;
	int bottom_start = 0;
	int bottom_end = 0;
	int top_segment = 0;
	int bottom_segment = 0;

	linecount = build_map_and_get_linecount(file, map);
	printf("linecount: %d\n", linecount);
	print_map(map);

	create_nodes_and_edges(linecount, map, nodes, edges);
	print_nodes_and_edges(linecount, nodes, edges);

	for(y = 0; y < linecount-1; y++){ /* Last line has no possible squares so don't test*/
		start = 0;
	 	printf("%d:",y); 
		for(start = 0; start < LINEMAX; start++){
			if(edges[y][start] < 1) break; /* reached end of line for pairs */
			top_segment = 0;
			bottom_segment = 0;
			bottom_start = 0;
			for(end = start; end < LINEMAX; end++){
				bottom_end = bottom_start; /* moving this from the outer loop to the inner loop may have been the key fix */
				top_segment += edges[y][end];
				bottom_segment = edges[y+top_segment][bottom_end];
				printf("\n\n");
				printf("          start %d           end %d      bottom start %d       bottom end %d\n", start, end, bottom_start, bottom_end);
				printf("       start: %d<%d>  ", nodes[y][start], edges[y][start]);
				printf("     end: %d<%d>", nodes[y][end], edges[y][end]);
				printf("  next start: %d<%d>  ", nodes[y][start+1], edges[y][start+1]);
				printf("next end: %d<%d>\n", nodes[y][end+1], edges[y][end+1]);
				printf("   b[%d]start: %d<%d>  ", y+top_segment, nodes[y+top_segment][bottom_start], edges[y+top_segment][bottom_start]);
				printf(" b[%d]end: %d<%d>\n", y+top_segment, nodes[y+top_segment][bottom_end], edges[y+top_segment][bottom_end]);
				
				if(!(nodes[y][end]) && !(edges[y][end])) {
					printf("Break - nodes and edges 0\n");
					break;
				}
				if(y+top_segment >= linecount) {
					printf("Continue - vertical segment fault\n");
					continue;
				}
				if(!(edges[y+top_segment][bottom_start])) {
						printf("Break - bottom edge nonexistent\n");
						break;
				}
				while(nodes[y][start] > nodes[y+top_segment][bottom_start] && ((nodes[y][start+1] != 0) && (bottom_start < linecount)) ){
					printf("While the top start x is greater than the bottom start x, and the edge's end node isn't a 0\n");
					printf("\nwhile nodes[y][start] > nodes[y+top_segment][bottom_start], increase bottom loops\n");
					printf("while nodes[%d][%d] > nodes[%d+%d][%d]   %d > %d\n", y,start,y,top_segment,bottom_start, nodes[y][start], nodes[y+top_segment][bottom_start]);
					bottom_start++;
					bottom_end++;
					
					printf("\nincreased bottom_start to %d", bottom_start);
					printf("\nincreased bottom_end to %d\n", bottom_end);
					printf("bottom segment is now %d\n", bottom_segment);
				}
				if (nodes[y][start] != nodes[y+top_segment][bottom_start]) {
					printf("No matching start #\n");
					break;
				}

				if(edges[y][end] < 1) {
					printf("break2 - forward edge is 0 \n");
					break; /* this doesn't need to break as the */
				}	
				printf("\t%d", nodes[y][start]);
				printf("<%d>", top_segment);
				printf("%d\n", nodes[y][end+1]);
				
				printf("\t%d", nodes[y+top_segment][bottom_start]);
				printf("<%d>", bottom_segment);
				printf("%d", nodes[y+top_segment][bottom_end+1]);
				printf("=nodes[%d + %d][%d]\n",y, top_segment, bottom_start);
				if (nodes[y][start] != nodes[y+top_segment][bottom_start] || (y+top_segment > linecount)) {
					printf("break3 - top start != bottom start\n");
					break; 
				}
				
			/* I think the "end" as in the last # position versus the end of where the edge extends to. or something. That's why I called it caboose before. */
				printf("\ttesting if top segment > bottom segment %d > %d\n", top_segment, bottom_segment);
				if (top_segment > bottom_segment){
					while(top_segment != bottom_segment && !(edges[y+top_segment][bottom_end] <= 0)){ /* maybe  need to do top_segment vs bottom_segment */
						if(edges[y][bottom_start] < 1 || edges[y+top_segment][bottom_end+1] < 1) break; /* reached end of line for pairs */
						if(bottom_segment>top_segment) break;
						bottom_segment+=edges[y+top_segment][++bottom_end];
						printf("\tbottom segment is now %d   ", bottom_segment);
						printf("\tbottom end is now %d\n", bottom_end);
						printf("%d == %d && %d == %d", top_segment, bottom_segment, nodes[y][end+1], nodes[y+top_segment][bottom_end+1]);
						if((top_segment==bottom_segment) && (nodes[y][end+1] == nodes[y+top_segment][bottom_end+1])){
							squarecount++;
							printf("\tSquarE!! %d\n", squarecount);
						}
					}
					
				} else {
					while(nodes[y][end+1] < nodes[y+top_segment][bottom_end+1] && !(edges[y][end] <= 0)){ /* maybe  need to do top_segment vs bottom_segment */
						if(edges[y][start] < 1) break; /* reached end of line for pairs */
						if(top_segment>bottom_segment) break;
						top_segment+=edges[y][end++];
						printf("\ttop segment is now %d\n", top_segment);
					}
					if((bottom_segment==top_segment) && (nodes[y][end+1] == nodes[y+top_segment][bottom_end+1])){
						squarecount++;
						printf("\tSquarE!! %d\n", squarecount);
					}
				}
			}
		}
			}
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
		for (j = 0; j < LINEMAX; j++){
			if(edges[i][j] >= 0) {printf("%d ", edges[i][j]);}
			else continue;
		}
	}
	*/


	fclose(file);
}

Bool check_square(int coords[LINEMAX][2]){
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

void create_nodes_and_edges(int linecount, int map[ROOT][ROOT], int nodes[ROOT][LINEMAX], int edges[ROOT][LINEMAX]){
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

void print_nodes_and_edges(int linecount, int nodes[ROOT][LINEMAX], int edges[ROOT][LINEMAX]){
	int y;
	int xcoord;
	for(y = 0; y < linecount; y++){
		if(y) printf("\n");
		printf("%d: ",y);
		for(xcoord = 0; xcoord < LINEMAX; xcoord++){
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

