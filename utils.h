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

static inline char* read_all_file(FILE* file) {
    int size = file_size(file);
    char* buffer = malloc(size + 1);
    fread(buffer,1,size,file);
    if(isspace(buffer[size - 1])) buffer[size - 1] = '\0';
    buffer[size] = '\0';
    return buffer;
}

static inline int buffer_size(char* buffer) {
    int size = 0;
    while(buffer[size] != '\0'){
        ++size;
    }
    return size;
}

#endif // UTILS_H