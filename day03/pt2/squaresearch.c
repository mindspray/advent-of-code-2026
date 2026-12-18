#include <stdio.h>
#define ROOT 141
#define LINEMAX 35

typedef enum { FALSE, TRUE } Bool;

int build_map_and_get_linecount(FILE* file, int map[ROOT][ROOT]);
void print_map(int map[ROOT][ROOT]);
void print_color_map(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy, int map[ROOT][ROOT]);
void print_line(int start, int end, int y, int map[ROOT][ROOT]);
Bool in_bounds(int i, int j, int map[ROOT][ROOT]);
Bool is_hash(int i, int j, int map[ROOT][ROOT]);
Bool is_unrotated_square(int i, int j, int sq, int map[ROOT][ROOT]);
Bool is_rotated_square(int i, int j, int sq, int offset, int map[ROOT][ROOT]);

int main(void){
	FILE* file = fopen("./input.txt", "r");
	int linecount = 0;
	int map[ROOT][ROOT] = {0};
	int nodes[ROOT][LINEMAX];
	int edges[ROOT][LINEMAX];
	int squarecount = 0;
	int unrot_squares = 0;
	int rot_squares = 0;
	int i = 0,  j = 0;
	int sq = 0;
	int offset;
	int squares[ROOT];
	int ax, ay, bx, by, cx, cy, dx, dy;
	Bool inspect = FALSE;
	
	linecount = build_map_and_get_linecount(file, map);
	printf("linecount: %d\n", linecount);
	print_map(map);

	for(i = 0; i < linecount-1; i++){ 
		for(j = 0; j < linecount-1; j++){ 
			if(is_hash(i, j, map)){ 
				if(in_bounds(i+1, j+1, map)){
					for(sq = 1; sq < (linecount-j); sq++){
						if(i+sq>linecount || j+sq > linecount) continue;
						if (in_bounds(i+sq, j+sq, map)) {
							if(is_unrotated_square(i, j, sq, map)) {
								unrot_squares++;
								squarecount++;
							}
						} 
					}
				}
				if (i < (linecount-1)){ 
					for(sq = 1; sq <= linecount; sq++){ 
						inspect = FALSE;
						for (offset = 1; offset <= linecount; offset++){
							if(sq+offset > linecount || i + sq + offset > linecount) continue;
							if(!in_bounds(i+offset, j+sq, map) || !in_bounds(i+sq+offset, j+sq-offset, map) || !in_bounds(i+(sq+offset)-offset, j-offset, map)) continue;
							if(is_rotated_square(i,j,sq,offset,map)){
								ax = j; ay = i; bx = j+sq; by = i+offset; cx = j+sq-offset; cy=i+sq+offset; dx= j-offset; dy = i+sq;
								if(bx >= linecount || cx >= linecount || dx >= linecount) continue;
								if(bx < 0 || cx < 0  || dx < 0) continue;
								if (inspect) printf("\t\t\t\x1b[104mInspect this i: %d j: %d sq: %d offset: %d\x1b[0m\n", i, j, sq, offset);
								printf("L sq: %d offset: %d TL:(%d,%d) TR:(%d,%d) BR:(%d,%d) BL:(%d,%d)\n",sq,offset,ax,ay,bx,by,cx,cy,dx,dy);
								printf("\t\t\t\trotated square!\n");
								squarecount++;
								rot_squares++;
								print_color_map(ax,ay,bx,by,cx,cy,dx,dy,map);
							}
						}
					}
				}
			}
		}
	}
	
	printf("squares: %d\n", squarecount);
	printf("90 degree: %d\n", unrot_squares);
	printf("rotated: %d\n", rot_squares);
	fclose(file);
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
void print_color_map(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy, int map[ROOT][ROOT]){
	int i, j;
	for(i = ay; i <= cy; i++){
		printf("%3d:", i);
		for(j = 0; j < ROOT; j++){
			if(j == ax && i == ay) printf("\x1b[101m%c", map[i][j]);
			else if(j == bx && i == by) printf("\x1b[101m%c", map[i][j]);
			else if(j == cx && i == cy) printf("\x1b[101m%c", map[i][j]);
			else if(j == dx && i == dy) printf("\x1b[101m%c", map[i][j]);
			else printf("\x1b[0m%c", map[i][j]);
		}
		printf("\x1b[0m\n");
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

Bool is_unrotated_square(int i, int j, int sq, int map[ROOT][ROOT]){
	return (is_hash(i+sq, j, map) && is_hash(i+sq, j+sq, map) && is_hash(i, j+sq, map)) ? TRUE : FALSE;
}
Bool is_rotated_square(int i, int j, int sq, int offset, int map[ROOT][ROOT]){
	return (is_hash(i+offset, j+sq, map) && is_hash(i+sq+offset, j+sq-offset, map) && is_hash(i+sq, j-offset, map)) ? TRUE : FALSE;
}
