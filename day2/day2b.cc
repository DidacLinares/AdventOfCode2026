#include "stdio.h"
#include "utils.h"
#include <map>
#include <string>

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

 //g++ -I.. -o day2b .\day2b.cc -fpermissive
 int main(int argc,char* argv[]) {
    if(argc < 2) usage(argv[0]);
    FILE *file = open_file(argv[1]);
    char* buffer = read_all_file(file);
    int result = 0;
    close_file(file);
    char* currentPos = waypoints;
    int i = 0;
    int steps = 0;
    int size = buffer_size(buffer);
    std::map<char,int> instructions;
    while(buffer[i] != '\0') {
        int count = instructions[buffer[i]];
        instructions[buffer[i]] = ++count;
        ++i;
    }

    for(i = 0; i < size; ++i) {
        int maxStep = 0;
        char maxInstruction;
        char* maxCurrentPos;
        for (auto it = instructions.begin(); it!= instructions.end(); ++it) {
            char* currentPosTmp = currentPos;
            if(it->second == 0) continue;
            int tmpStep = nextPosition(&currentPosTmp,it->first);
            if(tmpStep > maxStep) {
                maxStep = tmpStep;
                maxInstruction = it->first;
                maxCurrentPos = currentPosTmp;
            }
        }
        steps += maxStep;
        --instructions[maxInstruction];
        currentPos = maxCurrentPos;
    }
    printf("Result %d", steps);
}