#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>


int main(int argc, char **argv) {
    FILE *fptr = fopen(strcat(argv[1], ".txt"), "r");
    uint64_t total = 1;

    const int num = 1000;
    int ids[num] = {};
    size_t count[num] = {};
    int id;
    while (fscanf(fptr, "%i\n", &id) == 1) {
        for (int i = 0; i < num; ++i) {
            if (ids[i] == id) {
                ++count[i];
                break;
            } else if (count[i] == 0) {
                ids[i] = id;
                count[i] = 1;
                break;
            }
        }
    }

    int top[3];
    for (int i = 0; i < 3; ++i)
        top[i] = -1;

    for (int i = 0; i < num && count[i] > 0; ++i) {
        if (top[0] == -1 || count[i] > count[top[0]]) {
            int curr = count[i];
            int n;
            for (n = 1; n < 3 && (top[n] == -1 || curr > count[top[n]]); ++n) {
                top[n - 1] = top[n];
            }
            top[n - 1] = i;
        }
    }

    for (int i = 0; i < 3; ++i) {
        total *= ids[top[i]];
    }
    
    fclose(fptr);
    printf("%ld\n", total);
    
    return 0;
}
