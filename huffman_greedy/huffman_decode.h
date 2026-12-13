#ifndef HUFFMAN_DECODE_H
#define HUFFMAN_DECODE_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct
{
    // Data input (.huff), buffer dan ukurannya
    uint8_t *input_bytes;
    size_t input_size;

    // Hasil pembacaan map/header
    int dist_chara_cnt;
    char *chara_list;
    int *chara_cnt;
    int n_bit;
    size_t map_size;

    // Data hasil dekompresi
    uint8_t *output_bytes;
    size_t output_size;

    // Path file output
    char *output_path;
} huffman_decode_handle_t;

huffman_decode_handle_t *huffman_decode_new(const char *input_path, const char *output_path);

void huffman_decode_delete(huffman_decode_handle_t *h);

void huffman_decode_print_details(huffman_decode_handle_t *h);

// Menulis hasil dekompresi ke output_path
bool huffman_decode_out(huffman_decode_handle_t *h);

#endif
