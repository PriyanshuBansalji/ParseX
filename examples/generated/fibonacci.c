#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

int result;

int fibonacci(int n) {
    if ((n <= 1)) {
        return n;
    } else {
        int f1 = fibonacci((n - 1));
        int f2 = fibonacci((n - 2));
        return (f1 + f2);
    }
}


int main() {
    result = fibonacci(10);
    printf("%d\n", result);
    return 0;
}
