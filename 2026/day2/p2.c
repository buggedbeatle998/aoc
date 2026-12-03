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
    int nums[6] = {};
    char step;
    for (;fscanf(fptr, "%c", &step) == 1; ++nums[poses[step]]);
    ++total;
    for (int i = 0; i < 6; ++i) {
        total += 6 * nums[i] - 2;
    }
    
    fclose(fptr);
    printf("%ld\n", total);
    
    return 0;
}
