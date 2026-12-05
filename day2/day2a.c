#include "stdio.h"
#include "utils.h"


char* waypoints = "roygbv";

int nextPosition(char** currentPos, char nextPos) {
    int found = 0;
    int steps = 0;
    if(**currentPos == nextPos) return 6;
    while(!found) {
        while(**currentPos != '\0') {
            if(**currentPos == nextPos) {
                found = 1;
                break;
            }
            ++steps;
            ++(*currentPos);
        }
        if(found) break;
        *currentPos = waypoints;
    }
    return steps;
}

int main(int argc,char* argv[]) {
    if(argc < 2) usage(argv[0]);
    FILE *file = open_file(argv[1]);
    char* buffer = read_all_file(file);
    int result = 0;
    close_file(file);
    char* currentPos = waypoints;
    int i = 0;
    int steps = 0;
    while(buffer[i] != '\0') {
        // int before = steps;
        steps += nextPosition(&currentPos,buffer[i]);
        // printf("Main loop: pos:%c totalSteps%d nexposSteps: %d\n",buffer[i],steps,steps - before);
        ++i;
    }
    printf("Result %d", steps);
}