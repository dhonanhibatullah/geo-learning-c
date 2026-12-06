#include <stdio.h>

void print_float(float* arr, int size) {
}

void print_text(char* text, int size) {
}

int main() {
    // Kasus 1: Float biasa
    float pi = 3.14156;
    print_float(&pi, 1);

    // Kasus 2: Array
    float rata_rata[2] = {1.0, 2.0};
    print_float(rata_rata, 2);

    // Kasus 3: Float yang udah pointer
    float *pi_ptr = &pi;
    print_float(pi_ptr, 1);

    // Kasus Char
    char huruf = 'a';
    print_text(&huruf, 1);

    char paragraf[100] = "Nama saya Dhonan Nabil Hibatullah";
    print_text(paragraf, 100);

    return 0;
}