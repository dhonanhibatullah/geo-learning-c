#include <stdio.h>
#include <string.h>

int main() {
    char pesan_utama[100] = "Hello World!";
    char pesan_a[128];
    char pesan_b[128];

    strncpy(pesan_a, pesan_utama, 100);
    strncpy(pesan_b, pesan_utama, 100);

    // // Shallow copy
    // // pesan_a = pesan_utama;
    // // pesan_b = pesan_utama;

    printf("PESAN A: %s\n", pesan_a);
    printf("PESAN B: %s\n\n", pesan_b);

    pesan_utama[11] = ',';
    pesan_utama[12] = ' ';
    pesan_utama[13] = 'D';
    pesan_utama[14] = 'h';
    pesan_utama[15] = 'o';
    pesan_utama[16] = 'n';
    pesan_utama[17] = 'a';
    pesan_utama[18] = 'n';

    printf("PESAN A: %s\n", pesan_a);
    printf("PESAN B: %s\n\n", pesan_b);

    return 0;
}