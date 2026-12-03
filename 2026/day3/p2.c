#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>


int main(int argc, char **argv) {
    FILE *fptr = fopen(strcat(argv[1], ".txt"), "r");
    uint64_t total = 0;
    
    int size = 0;
    int cols;
    while (fscanf(fptr, "%*s%n\n", &cols) == 0)
        size += cols;
    char *map = malloc(sizeof(char) * size);
    int rows;
    
    fseek(fptr, 0, SEEK_SET);
    for (rows = 0; fscanf(fptr, "%s\n", map + cols * rows) == 1; ++rows);

    for (int i = 0; i < size - cols - 1; ++i) {
        if (i % cols == cols - 1)
            ++i;
        if (map[i] != '#')
            continue;
        int x = i % cols;
        int y = i / cols;
        for (int n = 1; x + n < cols && y + n < rows; ++n) {
            for (int dn = 0; y + n + dn < cols && x >= dn; ++dn) {
                total += map[i + dn * cols + n] == '#' && map[i + cols * n - dn] == '#' && map[i + cols * (n + dn) + n - dn] == '#';
            }
        }
    }
    
    fclose(fptr);
    printf("%ld\n", total);
    
    return 0;
}
