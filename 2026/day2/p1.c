#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>


int main(int argc, char **argv) {
    FILE *fptr = fopen(strcat(argv[1], ".txt"), "r");
    uint64_t total = 0;
    
    char poses[122] = {};
    poses['r'] = 0;
    poses['o'] = 1;
    poses['y'] = 2;
    poses['g'] = 3;
    poses['b'] = 4;
    poses['v'] = 5;
    char step;
    char pos = 0;
    while (fscanf(fptr, "%c", &step) == 1) {
        if (step < 'a')
            break;
        if (6 + poses[step] - pos > 6) {
            total += poses[step] - pos;
        } else {
            total += 6 + poses[step] - pos;
        }
        pos = poses[step];
    }
    
    fclose(fptr);
    printf("%ld\n", total);
    
    return 0;
}
