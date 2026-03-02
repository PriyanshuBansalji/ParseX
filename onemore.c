#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

int myarr[5];
int j = 0;
int temp = 0;


int main() {
    while ((j < 5)) {
        scanf("%d", &temp);
        myarr[j] = temp;
        j = (j + 1);
    }
    int sum = 0;
    int i = 0;
    while ((i < 5)) {
        sum = (sum + myarr[i]);
        i = (i + 1);
    }
    printf("%d\n", sum);
    return 0;
}
