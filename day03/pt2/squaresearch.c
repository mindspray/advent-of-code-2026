#include <stdio.h>
#define ROOT 141
#define LINEMAX 35

typedef enum { FALSE, TRUE } Bool;

int build_map_and_get_linecount(FILE* file, int map[ROOT][ROOT]);
void print_map(int map[ROOT][ROOT]);
void print_line(int start, int end, int y, int map[ROOT][ROOT]);
Bool in_bounds(int i, int j, int map[ROOT][ROOT]);
Bool is_hash(int i, int j, int map[ROOT][ROOT]);
Bool is_unrotated_square(int i, int j, int sq, int map[ROOT][ROOT]);

int main(void){
	FILE* file = fopen("./test.txt", "r");
	int linecount = 0;
	int map[ROOT][ROOT] = {0};
	int nodes[ROOT][LINEMAX];
	int edges[ROOT][LINEMAX];
	int squarecount = 0;
	int i = 0,  j = 0;
	int sq = 0;
	int offset;
	int squares[ROOT];
	
	linecount = build_map_and_get_linecount(file, map);
	printf("linecount: %d\n", linecount);
	print_map(map);

	for(i = 0; i < linecount; i++){ /* for every row */
		for(j = 0; j < linecount; j++){ /* for every col */
			if(is_hash(i, j, map)){ /* if current pos is a hash */
				if(in_bounds(i+1, j+1, map)){ /* if can make a unit square with TL origin */
					for(sq = 1; sq < (linecount-j); sq++){ /* for current col index to the root minus that col index e.g... 141 - 0, 141 - 1, 141-2,... 141-140 */
						/*if(!in_bounds(i+sq, j+sq, map)) break; if the current square 'end' is in bound */
						if (in_bounds(i+sq, j+sq, map)) { /* if the current square is in bounds and each corner is a hash */
							if(is_unrotated_square(i, j, sq, map)) squarecount++;
						} 
					}
				}
				if (j>0 && (j < (linecount-1)) && (i < (linecount-1))){ /* if not on edge cols */
						printf("i: %d j: %d\n", i, j);
						for(sq = 1; sq <= linecount; sq++){ /* sq could init as 1 or 2. sq is exclusive meaure of edge not inclusive of ends */
							printf("Running sq %d/%d\n", sq, linecount);
							for (offset = 1; offset <= sq; offset++){
								/*if(j<(linecount/2)){*/
									printf("i: %d j: %d sq: %d offset: %d\n", i, j, sq, offset);
									printf("TL:(%d,%d) TR:(%d,%d) BR:(%d,%d) BL:(%d,%d)\n", j, i, j+sq, i+offset, j+sq-offset, i+sq+offset, j-offset, i+(sq+offset)-offset);
									if(is_hash(i+offset, j+sq, map) && is_hash(i+sq+offset, j+sq-offset, map) && is_hash(i+(sq+offset)-offset, j-offset, map)){
										printf("rotated square!\n");
										squarecount++;
									}
								/*} */
					/* It's double counting squares. Either do a squares array to mark seen or find more elegant solution. Could just save the coords for that row's pass reset on new row.
						Eyes getting heavy, will fix tomrrow.*/
								/*if (j>=(linecount/2)) {*/
									printf("flipping\n");
									printf("i: %d j: %d sq: %d offset: %d\n", i, j, sq, offset);
									printf("TL:(%d,%d) TR:(%d,%d) BR:(%d,%d) BL:(%d,%d)\n", j, i, j-sq, i+offset, j-sq+offset, i+sq+offset, j+offset, i+(sq+offset)-offset);
									if(is_hash(i+offset, j-sq, map) && is_hash(i+sq+offset, j-sq+offset, map) && is_hash(i+(sq+offset)-offset, j+offset, map)){
										printf("rotated square!\n");
										squarecount++;
									}
							/*	}*/
							}
						}
				/*	}*/
				}
			}
		}
	}

	
	printf("squares: %d\n", squarecount);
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
