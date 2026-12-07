#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "utils.h"

#define DEBUG 0

/*
With AleixLinares' collaboration

Un metode que rep una pos pivot, una llista de pos dels arbres i la matriu amb el mapa.
-Per cada posició de la llista amb aquest pivot:
    - cacluar la distancia amb el pivot (x1 y1) y la posició actual (x2 y2) distancia (d1,d2) = (x2 - x1, y2 - y1)
    - ara hem de trobar 2 posicions més: 1ra posició que esta a la distencia inversa (d2,-d1) i la 2na posició esta a (d1,d2) de la 1ra
-Treure de la llista aquest pivot al acabar i fer aixo amb totes les pos dels arbres com a pivot
*/

typedef struct
{
    int x;
    int y;
} Pos;


int find_squares_for_pos(Pos* tree_positions, int tree_positions_size, char* map, int map_rows, int map_cols, int pivot_index) {
    int result = 0;
    Pos pivot = tree_positions[pivot_index];
    for(int i = pivot_index + 1; i < tree_positions_size; ++i) {
        Pos current = tree_positions[i];
        Pos distance = {current.x - pivot.x,current.y - pivot.y};
        Pos distance_inverse = {distance.y,-distance.x};
        Pos found_pos = {pivot.x + distance_inverse.x,pivot.y + distance_inverse.y};
        if(found_pos.x < 0 || found_pos.x >= map_rows || found_pos.y < 0 || found_pos.y >= map_cols) continue;
        if(map[found_pos.x * map_cols + found_pos.y] != '#') continue;
        Pos oposite_found_pos = {found_pos.x + distance.x,found_pos.y + distance.y};
        if(oposite_found_pos.x < 0 || oposite_found_pos.x >= map_rows || oposite_found_pos.y < 0 || oposite_found_pos.y >= map_cols) continue;
        if(map[oposite_found_pos.x * map_cols + oposite_found_pos.y] != '#') continue;
        if(pivot_index == 0 && DEBUG) {
            printf("Index: %d  Pivot: Pos.x: %d Pos.y: %d \n",i,pivot.x,pivot.y);
            printf("current: Pos.x: %d Pos.y: %d  \n",tree_positions[i].x,tree_positions[i].y);
            printf("distance: Pos.x: %d Pos.y: %d  \n",distance.x,distance.y);
            printf("distance_inverse: Pos.x: %d Pos.y: %d  \n",distance_inverse.x,distance_inverse.y);
            printf("found_pos: Pos.x: %d Pos.y: %d  \n",found_pos.x,found_pos.y);
            printf("oposite_found_pos: Pos.x: %d Pos.y: %d  \n",oposite_found_pos.x,oposite_found_pos.y);
            printf("\n");
        }
        ++result;
    }
    map[pivot.x * map_cols + pivot.y] = '.'; // Invalidate pivot so we don't count the same squares twice.
    return result;
}

int main(int argc,char* argv[]) {
    if(argc < 2) usage(argv[0]);
    FILE *file = open_file(argv[1]);
    int cols = file_line_size(file);
    int rows = file_line_count(file);
    char* map = malloc(rows * cols);
    int i = 0;
    char* buffer = malloc(cols + 2);
    while(fgets(buffer,cols + 2,file)) {
        int size = strcspn(buffer, "\n"); 
        memcpy(map + i*cols, buffer, size);
        ++i;
    }

    int tree_count = 0;
    for(i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if(map[i*cols+j] == '#') ++tree_count;
        }
    }

    if(DEBUG) printf("treescount = %d\n",tree_count);
    Pos* tree_positions = malloc(tree_count * sizeof(Pos));
    int index = 0;
    for(i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if(map[i*cols+j] == '#') tree_positions[index++] = (Pos){i,j};
        }
    }

    int result = 0;
    for(i = 0; i < tree_count; ++i) {
        result += find_squares_for_pos(tree_positions,tree_count,map,rows,cols,i); 
        if(DEBUG) ("Index: %d Pos.x: %d Pos.y: %d\n",i,tree_positions[i].x,tree_positions[i].y);
    }
    printf("Result %d", result);
}
