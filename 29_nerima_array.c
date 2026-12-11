#include <stdio.h>

float avg(float *data, int n) {
    float sum = 0;
    for (int i = 0; i < n; i ++) {
        sum += data[i];
    }
    return sum / (float)n;
}

int main() {
    float data_nilai[5] = {8.0, 9.0, 10.0, 9.5, 7.0};
    float rata_rata = avg(data_nilai, 5);

    printf("rata-rata: %f\n", rata_rata);

    return 0;
}