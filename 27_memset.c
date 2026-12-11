#include <stdio.h>
#include <stdint.h>
#include <string.h>

int main() {
    uint8_t nilai[5] = {1, 2, 3, 4, 5};

    for (int i = 0; i < 5; i++) {
        printf("%u ", nilai[i]);
    }
    printf("\n");

    memset(nilai, 67, 5 * sizeof(uint8_t));

    for (int i = 0; i < 5; i++) {
        printf("%u ", nilai[i]);
    }
    printf("\n");

    return 0;
}