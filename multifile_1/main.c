// STUDI KASUS
/*
    Kita ingin membuat library matematika sendiri
    Setelah itu, kita bisa membuat rumus geometri
*/

#include <stdio.h>
#include "geo_math.h"

int main() {
  float a = 100.0;
  float b = 58.0;

  float hasil = sub(a, b);

  printf("hasil = %f\n", hasil);

  return 0;
}