#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char pi_str[32] = "3.14156";
    char year[24] = "2026";

    float pi_f = atof(pi_str);
    int year_i = atoi(year);

    printf("%f\n", pi_f);
    printf("%d\n", year_i);

    return 0;
}