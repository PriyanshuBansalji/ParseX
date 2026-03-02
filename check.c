#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

int a = 5;
float b = 5.5;
int ch = 0;


int main() {
    if ((a < b)) {
        while ((ch != a)) {
            printf("%d\n", ch);
            ch = (ch + 1);
        }
    } else {
        printf("b is larger\n");
    }
    return 0;
}
