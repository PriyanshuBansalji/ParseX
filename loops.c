#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

int i = 1;


int main() {
    while ((i <= 10)) {
        if (((i % 2) == 0)) {
            printf("%d\n", i);
        }
        i = (i + 1);
    }
    return 0;
}
