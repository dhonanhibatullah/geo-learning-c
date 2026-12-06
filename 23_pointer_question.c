#include <stdio.h>

int main () {
    int a = 12;
    int b = 32;


    // Case 1: Sebagai Deklarasi Variabel Pointer
    // Ini artinya, variabel ini, berisi alamat dari sebuah integer
    int *ptr_a = &a;

    // atau

    int *ptr_b;
    ptr_b = &b;


    // Case 2: Buat Mengubah Nilai
    *ptr_a = 20;
    *ptr_b = 100;


    // Case 3: Mengakses Nilai
    int val_a = *ptr_a;
    int val_b = *ptr_b;


    // Kasus Printf
    printf("nilai a: %d\n", ptr_a); // ini alamat aja
    printf("nilai a: %d\n", *ptr_a); // ini benar

    return 0;
}