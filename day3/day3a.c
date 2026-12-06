#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "utils.h"

int main(int argc,char* argv[]) {
    if(argc < 2) usage(argv[0]);
    FILE *file = open_file(argv[1]);
    int cols = file_line_size(file);
    int rows = file_line_count(file);
    char* map = malloc(rows * cols);
    char* buffer = malloc(cols + 2);
    int i = 0;
    int result = 0;
    while(fgets(buffer,cols + 2,file)) {
        int size = strcspn(buffer, "\n"); 
        memcpy(map + i*cols, buffer, size);
        ++i;
    }
    for(i = 0; i < rows; ++i) {
        for(int j = 0; j < cols; ++j) {
            if(map[i*cols + j] != '#') continue;
            for(int k = j + 1; k < cols; ++k) {
                if(map[i*cols + k] != '#') continue;
                int distance = k-j;
                int newRow = i + distance;
                if(newRow >= rows) continue;
                if(map[newRow * cols + j] != '#') continue;
                if(map[newRow * cols + k] != '#') continue;
                ++result;
            }
        }
    }
    printf("Result %d", result);
}