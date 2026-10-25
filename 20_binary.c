#include <stdio.h>
#include <stdint.h>

int main() {
    // uint8_t angka = 0b11001010;
    // uint8_t negasi = ~angka;
    
    // printf("%08b\n", angka);
    // printf("%08b\n", negasi);

    // uint8_t a = 0b1101;
    // uint8_t b = 0b1011;
    // uint8_t c = a ^ b;

    // printf("%04b\n", c);

    // int a = 12;
    // int b = 12 << 2;

    // printf("%d\n", b);

    int x = 89172398; // 4-BYTE
    printf("%032b\n",x);

    uint8_t *x_arr;
    x_arr = &x;

    for (int i = 3; i >= 0; i--) {
        printf("%08b", x_arr[i]);
    }
    printf("\n");

    return 0;
}