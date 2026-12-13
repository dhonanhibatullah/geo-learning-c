#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct
{
    // Data input, buffer dan ukurannya, step 0
    uint8_t *input_bytes;
    size_t input_size;

    // Path file output, disimpan supaya huffman_out() tahu mau menulis ke mana
    char *output_path;

    // Data hasil pemprosesan, step 1
    int dist_chara_cnt;
    char *chara_list;
    int *chara_cnt;
    int n_bit;

    // Data hasil
    uint8_t *output_bytes;
    size_t output_size;
    uint8_t *output_map_bytes;
    size_t output_map_size;
} huffman_handle_t;

huffman_handle_t *huffman_new(const char *input_path, const char *output_path);

void huffman_delete(huffman_handle_t *h);

void huffman_print_details(huffman_handle_t *h);

// Menulis map + data hasil kompresi ke output_path
bool huffman_out(huffman_handle_t *h);

#endif