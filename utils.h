#ifndef UTILS_H
#define UTILS_H
#include "stdio.h"
#include "stdlib.h"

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
static inline void close_file(FILE *file) {
    fclose(file);
}

#endif // UTILS_H