#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

int h[5];


int main() {
    h[0] = 1;
    h[1] = 2;
    h[2] = 3;
    h[3] = 4;
    h[4] = 5;
    int i = 0;
    while ((i < 5)) {
        printf("%d\n", h[i]);
        i = (i + 1);
    }
    return 0;
}
