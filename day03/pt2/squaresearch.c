#include <stdio.h>
#define ROOT 141
#define LINEMAX 35

typedef enum { FALSE, TRUE } Bool;

void create_nodes_and_edges(int linecount, int map[ROOT][ROOT], int nodes[ROOT][LINEMAX], int edges[ROOT][LINEMAX]);
void print_nodes_and_edges(int linecount, int nodes[ROOT][LINEMAX], int edges[ROOT][LINEMAX]);
int build_map_and_get_linecount(FILE* file, int map[ROOT][ROOT]);
void print_map(int map[ROOT][ROOT]);
void print_line(int start, int end, int y, int map[ROOT][ROOT]);
Bool in_bounds(int i, int j, int map[ROOT][ROOT]);
Bool is_hash(int i, int j, int map[ROOT][ROOT]);
Bool check_square(int coords[ROOT*ROOT][2]);

int main(void){
	FILE* file = fopen("./input.txt", "r");
	int linecount = 0;
	int map[ROOT][ROOT] = {0};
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
	int i = 0,  j = 0;
	int sq = 0;
	int run = 0;
	int offset;
	
	printf("test ");
	linecount = build_map_and_get_linecount(file, map);
	printf("linecount: %d\n", linecount);
	print_map(map);

	/*create_nodes_and_edges(linecount, map, nodes, edges);
	print_nodes_and_edges(linecount, nodes, edges);*/

	for(i = 0; i < ROOT; i++){ /* for every row */
		for(j = 0; j < ROOT; j++){ /* for every col */
			if(is_hash(i, j, map) && in_bounds(i+1, j+1, map)){ /* if current pos is a hash and can make a unit square */
				for(sq = 1; sq < (ROOT-j); sq++){ /* for current col index to the root minus that col index e.g... 141 - 0, 141 - 1, 141-2,... 141-140 */
					if(!in_bounds(i+sq, j+sq, map)) break; /*if the current square 'end' is in bound */
					/*if(!in_bounds(sq+1, sq+1, map)) break;  if the next expansion of the square is in bound */
					if (in_bounds(i+sq, j+sq, map)) { /* if the current square is in bounds and each corner is a hash */
						printf("%c", (char)map[i+sq][j+sq]);
						if(	is_hash(i+sq, j, map) &&
							is_hash(i+sq, j+sq, map) &&
							is_hash(i, j+sq, map)) {	 
							printf("i:%d j:%d sq:%d\n", i, j, sq);
							squarecount++;
							printf("square %d!\n", squarecount);
						}
					}
				}
				printf("\n");
			}
		}
	}

	/*
	for(y = 0; y < linecount-1; y++){
	 	printf("%d:",y); 
		for(start = 0; start < LINEMAX; start++){
			top_segment = bottom_segment =  0;
			for(end = start; end < LINEMAX; end++){
				if(edges[y][end] < 1)  break;
				bottom_end = bottom_start = 0;
				top_segment += edges[y][end];
				bottom_segment = edges[y+top_segment][bottom_end];
				if(!bottom_segment)  continue;
				if(!(nodes[y][end]) && !(edges[y][end])) break;
				if(y+top_segment >= linecount) continue;
				if(!(edges[y+top_segment][bottom_start])) continue;

				if(nodes[y][start] > nodes[y+top_segment][bottom_start]){
				
					while((nodes[y][start] > nodes[y+top_segment][bottom_start]) && edges[y+top_segment][bottom_end] > 0) {
						bottom_start++;
						bottom_end++;
						bottom_segment = edges[y+top_segment][bottom_end];
					}
					
				} else if (nodes[y][start] < nodes[y+top_segment][bottom_start]) { continue ; }
				
				if (nodes[y][start] != nodes[y+top_segment][bottom_start]) {
					continue;
				} else {
					printf(" %d > %d", nodes[y][start], nodes[y+top_segment][bottom_start]);
					printf("\tStarts match!\n");	
				}
					printf("\n\tbottom_start now %d   ", bottom_start);
					printf("bottom segment is now %d   ", bottom_segment);
					printf("bottom_end now %d\n", bottom_end);
				printf("\n");
				printf("  [s:%d e:%d bs:%d be:%d] ", start, end, bottom_start, bottom_end);
				printf("top start: %d<%d> ", nodes[y][start], edges[y][start]);
				printf("top end: %d<%d> ", nodes[y][end], edges[y][end]);
				printf("next start: %d<%d> ", nodes[y][start+1], edges[y][start+1]);
				printf("next end: %d<%d>\n", nodes[y][end+1], edges[y][end+1]);
				printf("  bt[%d]start: %d<%d> ", y+top_segment, nodes[y+top_segment][bottom_start], edges[y+top_segment][bottom_start]);
				printf("bt[%d]end: %d<%d> ", y+top_segment, nodes[y+top_segment][bottom_end], edges[y+top_segment][bottom_end]);
				printf("top_segment <%d> bottom_segment <%d>\n", top_segment, bottom_segment);
				

				if(edges[y][end] < 1) {
					printf("break2 - forward edge is 0 \n");
					break;
				}	
				
				if (nodes[y][start] != nodes[y+top_segment][bottom_start] || (y+top_segment > linecount)) {
					printf("break3 - top start != bottom start\n");
					break; 
				}
				
				if (top_segment > bottom_segment){
					while(top_segment != bottom_segment && !(edges[y+top_segment][bottom_end] <= 0)){ 
						if(edges[y+top_segment][bottom_start] < 1 || edges[y+top_segment][bottom_end+1] < 1) {
							printf("Break - bottom segment less than 0\n");
							break; 
						}
						bottom_segment+=edges[y+top_segment][++bottom_end];
						
						if(bottom_segment>top_segment) {
							printf("Break - Bottom segment exceeds top\n");
							break;
						}
					}
				}
				if (top_segment == bottom_segment) {
					printf("[top]%3d: %d", y, nodes[y][start]);
					printf("<%d>", top_segment);
					printf("%d\t\t\t", nodes[y][end+1]);
					print_line(nodes[y][start], nodes[y][end+1], y, map);

					printf("[btm]%3d: %d", y+top_segment, nodes[y+top_segment][bottom_start]);
					printf("<%d>", bottom_segment);
					printf("%d", nodes[y+top_segment][bottom_end+1]);
					printf("=nodes[%d + %d][%d]\t",y, top_segment, bottom_start);
					print_line(nodes[y+top_segment][bottom_start], nodes[y+top_segment][bottom_end+1], y+top_segment, map);
					printf("\n");
					if((top_segment==bottom_segment) && (nodes[y][end+1] == nodes[y+top_segment][bottom_end+1])){
						squarecount++;
						printf("\t//////////////////\n");
						printf("\t/// SquarE!! %d ///\n", squarecount);
						printf("\t//////////////////\n");
					}
						
				} else {
						printf("Break - Bottom segment exceeds top\n");
						continue;
					}
			}
		}
		printf("\n");
	}
	*/
	printf("squares: %d\n", squarecount);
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

void print_line(int start, int end, int y, int map[ROOT][ROOT]){
	int j;
	printf("%3d:", y);
	for(j = 0; j < ROOT; j++){
		if (j == start || j == end) printf("\x1b[41m%c", map[y][j]);
		else printf("\x1b[0m%c", map[y][j]);
		if (map[y][j] == 0) continue;
	}
	printf("\x1b[0m\n");
}

Bool is_hash(int i, int j, int map[ROOT][ROOT]){
	return ((char)map[i][j] == '#') ? TRUE : FALSE;
}

Bool in_bounds(int i, int j, int map[ROOT][ROOT]){
	return ((char)map[i][j] == '.' || (char)map[i][j] == '#') ? TRUE : FALSE;
}
