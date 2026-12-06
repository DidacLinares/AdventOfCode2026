#ifndef UTILS_H
#define UTILS_H
#include "stdio.h"
#include "stdlib.h"
#include <string.h>
#include <ctype.h>

static inline void usage(char* program_name) {
    char* program_name_modified = strrchr(program_name, '\\');

    if (program_name_modified == NULL) program_name_modified = strrchr(program_name, '/');

    program_name = (program_name != NULL) ? program_name_modified + 1 : program_name;
    printf("Use: %s input.txt\n",program_name);
    exit(EXIT_FAILURE);
}
static inline FILE* open_file(char* file_name) {
    FILE *file =  fopen(file_name, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);       
    }
    return file;
}
static inline void close_file(FILE* file) {
    fclose(file);
}

static inline int file_size(FILE* file) {
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);
    return file_size;
}

static inline int file_line_size(FILE* file) {
    char buffer[4096];
    int bytes,size = 0;
    while ((bytes = fread(buffer, 1, 4096, file)) > 0) {
        char* newline = (char*)memchr(buffer, '\n', bytes);
        if(newline != NULL) {
            size += (newline - buffer) + 1;
            break;
        }
        size += bytes;
    }   
    rewind(file);
    return size;
}

static inline int file_line_count(FILE* file) {
    char buffer[4096];
    int bytes, lines = 0;
    char last_char = '\n';

    while ((bytes = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        char* newline = buffer;
        char* end = buffer + bytes;
        while ((newline = (char*)memchr(newline, '\n', end - newline)) != NULL) {
            ++lines;
            ++newline;
        }
        last_char = buffer[bytes - 1];
    }
    
    if (last_char != '\n') { // Counts the last line if it doesn't end with '\n'.
        ++lines;
    }

    rewind(file);
    return lines;
}


static inline char* read_all_file(FILE* file) {
    int size = file_size(file);
    char* buffer = (char*)malloc(size + 1);
    fread(buffer,1,size,file);
    if(isspace(buffer[size - 1])) buffer[size - 1] = '\0';
    buffer[size] = '\0';
    return buffer;
}

static inline char* read_file_as_matrix(FILE* file) {
    int cols = file_line_size(file);
    int rows = file_line_count(file);
    char* map = (char*)malloc(rows * cols);
    char* buffer = (char*)malloc(cols + 2);
    int i = 0;
    while(fgets(buffer,cols + 2,file)) {
        int size = strcspn(buffer, "\n");
        memcpy(map + i*cols, buffer, size);
        ++i;
    }
    for(i = 0; i < rows; ++i) {
        for(int j = 0; j < cols; ++j) {
            printf("%c", map[i*cols + j]);
        }
        printf("\n");
    }
}

static inline int buffer_size(char* buffer) {
    int size = 0;
    while(buffer[size] != '\0'){
        ++size;
    }
    return size;
}

#endif // UTILS_H