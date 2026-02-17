#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

int numbers[5];


int main() {
    numbers[0] = 10;
    numbers[1] = 20;
    numbers[2] = 30;
    numbers[3] = 15;
    numbers[4] = 25;
    int sum = 0;
    int i = 0;
    while ((i < 5)) {
        sum = (sum + numbers[i]);
        i = (i + 1);
    }
    printf("%d\n", sum);
    return 0;
}
