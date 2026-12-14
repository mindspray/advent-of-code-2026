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
	FILE* file = fopen("./input.txt", "r");
	int linecount = 0;
	int map[ROOT][ROOT] = {0};
	int nodes[ROOT][LINEMAX];
	int edges[ROOT][LINEMAX];
	int squarecount = 0;
	int i = 0,  j = 0;
	int sq = 0;
	int offset;
	
	printf("test ");
	linecount = build_map_and_get_linecount(file, map);
	printf("linecount: %d\n", linecount);
	print_map(map);

	for(i = 0; i < ROOT; i++){ /* for every row */
		for(j = 0; j < ROOT; j++){ /* for every col */
			if(is_hash(i, j, map) && in_bounds(i+1, j+1, map)){ /* if current pos is a hash and can make a unit square */
				for(sq = 1; sq < (ROOT-j); sq++){ /* for current col index to the root minus that col index e.g... 141 - 0, 141 - 1, 141-2,... 141-140 */
					if(!in_bounds(i+sq, j+sq, map)) break; /*if the current square 'end' is in bound */
					if (in_bounds(i+sq, j+sq, map)) { /* if the current square is in bounds and each corner is a hash */
						/*printf("%c", (char)map[i+sq][j+sq]);*/
						if(is_unrotated_square(i, j, sq, map)) {	 
							squarecount++;
							/* printf("square %d!\n", squarecount);*/
						}
						/* I need to add another check for rotated squares. An idea of what to do can be gleaned from looking at the minimal case
							.##
							#.#
							.#.
							I added a trip up in the TR corner to illustrate the algo.
							It needs to, when it arrives at a hash, create a minimal box around it with the hash at the top, and then
							as the test square enlarges, iterate along each edge point that is not a corner. as it does, it needs to check for
							matching hashes at whatever the appropriate offset is for that side/axis matching the offset of the original hash
							at the top.

							hmmm.. i need sanity checks for the box. i need to not just blindly run this test when i find a hash but rather if the hash isn't at a corner
						
							.#...
							.....
							.....
							.....
							.....
							if hash encountered at non-corner, create minimal box with it at apex of diamond
							.#...
							?.?..
							.?...
							.....
							.....
							the ? indicate tests. if a ? exceeds bounds, maybe go to next test.

							Then do tests at each offset from corner+1/-1 to center aka len/2
							.#...
							....?
							.....
							?....
							...?.

							..#..
							.....
							?...?
							.....
							..?..

							...#.
							?....
							.....
							....?
							.?...

						*/
					}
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
