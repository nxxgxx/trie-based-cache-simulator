#include <stdio.h>
#include "genrand.h"  // Include your header

int main() {
    printf("Random number (1-100): %lld\n", rand_range(1, 100));
    printf("Random number (0-50): %lld\n", rand_range(0, 50));
    printf("Random number (0-1000): %lld\n", rand_range(0, 1000));

    char str[11];
    random_string(10, str);
    printf("Random string of length 10: %s\n", str);

    return 0;
}
