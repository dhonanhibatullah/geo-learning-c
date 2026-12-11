#include <stdio.h>
#include <string.h>

int main() {
    int day = 21;
    int month = 10;
    int year = 2018;

    char date[64];

    // sprintf(date, "%d/%d/%d", day, month, year);
    sprintf(date, "%d-%d-%d", month, day, year);

    printf("%s\n", date);

    return 0;
}
