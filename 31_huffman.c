#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

const char* INPUT_TEXT = "BABA BACA BUKU";
char chara_list[128] = {0};
int chara_cnt[128] = {0};
int chara_cursor = 0; // equals length
int chara_map[128] = {0};
int n_bit = 0;
int target_size = 0;

bool check_chara_exists(int check_idx) {
    for (int i = 0; i < chara_cursor; i++) {
        if (chara_list[i] == INPUT_TEXT[check_idx]) { 
            chara_cnt[i] += 1;
            return true;
        }
    }
    return false;
}

void init_chara_list() {
    for (int i = 0; i < strlen(INPUT_TEXT); i++) {
        if (!check_chara_exists(i)) {
            chara_list[chara_cursor] = INPUT_TEXT[i];
            chara_cnt[chara_cursor] += 1;
            chara_cursor++;
        }
    }
    
    for (int i = 0; i < chara_cursor; ++i) {
        printf("%c ", chara_list[i]);
    }
    printf("\n");
    for (int i = 0; i < chara_cursor; ++i) {
        printf("%d ", chara_cnt[i]);
    }
    printf("\n");
    printf("ada %d huruf\n", chara_cursor);
}

void calc_n_bit() {
    n_bit = (int)(ceil(log2((double)chara_cursor)));
    printf("menggunakan sistem %d-bit\n", n_bit);
    
    int bit_size = n_bit * strlen(INPUT_TEXT);
    target_size = ((bit_size / 8) + 1);
    printf("ukuran awal:  %ld B\n", strlen(INPUT_TEXT));
    printf("ukuran akhir: %d B\n", target_size);
}

int chara_to_bits(char x) {
    for (int i = 0; i < chara_cursor; ++i) {
        if (chara_list[i] == x) {
            return i;
        }
    }
}

int main() {
    init_chara_list();
    calc_n_bit();
    return 0;
}