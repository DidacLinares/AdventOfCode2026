#include "stdio.h"
#include "stdlib.h"
#include <string.h>
#include "utils.h"


typedef struct {
    int number;
    int count;
} CommonNumber;

int main (int argc,char* argv[]) {
    if(argc < 2) usage(argv[0]);
    FILE *file = open_file(argv[1]);
    char buffer[256];
    int max = 0;
    while(fgets(buffer,256,file)){
        int num = atoi(buffer);
        if(num > max) max = num;
    }

    rewind(file);

    int* counts = calloc(sizeof(int)*max + 1,sizeof(int));
    while(fgets(buffer,256,file)){
        int num = atoi(buffer);
        ++counts[num];
    }

    CommonNumber common1;
    CommonNumber common2;
    CommonNumber common3;

    if(counts[0] > counts[1] && counts[0] > counts[2]) {
        common1.count = counts[0];
        common1.number = 0;
        if(counts[1] > counts[2]) {
            common2.number = 1;
            common2.count = counts[1];
            common3.number = 2;
            common3.count = counts[2];
        }
        else {
            common2.number = 2;
            common2.count = counts[2];
            common3.number = 1;
            common3.count = counts[1];
        }
    }
    else if(counts[1] > counts[0] && counts[1] > counts[2]) {
        common1.number = 1;
        common1.count = counts[1];
        if(counts[0] > counts[2]) {
            common2.number = 0;
            common2.count = counts[0];
            common3.number = 2;
            common3.number = counts[2];
        }
        else {
            common2.number = 2;
            common2.count = counts[2];
            common3.number = 0;
            common3.count = counts[0];
        }
    }
    else {
        common1.number = 2;
        common1.count = counts[2];
        if(counts[0] > counts[1]) {
            common2.number = 0;
            common2.count = counts[0];
            common3.number = 1;
            common3.count = counts[1];
        }
        else {
            common2.number = 1;
            common2.count = counts[1];
            common3.number = 0;
            common3.count = counts[0];
        }
    }

    for(int i = 3; i <= max; ++i)
    {
        if(counts[i] > common3.count) {
            if(counts[i] > common2.count) {
                if(counts[i] > common1.count) {
                    common3.number = common2.number;
                    common2.number = common1.number;
                    common1.number = i;
                    common3.count = common2.count;
                    common2.count = common1.count;
                    common1.count = counts[i];
                }
                else {
                    common3.number = common2.number;
                    common2.number = i;
                    common3.count = common2.count;
                    common2.count = counts[i];
                }
            }
            else {
                common3.number = i;
                common3.count = counts[i];
            }
        }
    }

    printf("Result:%d \n",common1.number*common2.number*common3.number);
    
    return EXIT_SUCCESS; 
}