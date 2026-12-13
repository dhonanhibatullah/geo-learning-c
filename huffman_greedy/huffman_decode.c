#include "huffman_decode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ________[ Deklarasi fungsi per tahap ]________ */

// Step 0:  Membaca seluruh isi file .huff
bool read_input_file(huffman_decode_handle_t *h, const char *input_path);

// Step 1:  Membaca map/header
//          - n_bit
//          - jumlah chara unik
//          - daftar chara dan count
bool parse_map(huffman_decode_handle_t *h);

// Step 2:  Alokasi buffer hasil dekompresi
bool alloc_decoded_output(huffman_decode_handle_t *h);

// Step 3:  Helper untuk membaca satu bit
uint8_t read_bitbang(uint8_t *buf, int bit_pos);

// Step 4:  Mengubah bit kembali menjadi karakter
bool calc_decoded_output(huffman_decode_handle_t *h);

/* ________[ Implementasi fungsi publik ]________ */

huffman_decode_handle_t *huffman_decode_new(const char *input_path, const char *output_path)
{
    if (input_path == NULL || output_path == NULL)
    {
        return NULL;
    }

    // calloc supaya semua isi struct awalnya 0 / NULL
    huffman_decode_handle_t *h =
        (huffman_decode_handle_t *)calloc(1, sizeof(huffman_decode_handle_t));
    if (h == NULL)
    {
        return NULL;
    }

    // Simpan salinan output_path
    size_t panjang_path = strlen(output_path) + 1;
    h->output_path = (char *)malloc(panjang_path * sizeof(char));
    if (h->output_path == NULL)
    {
        huffman_decode_delete(h);
        return NULL;
    }
    memcpy(h->output_path, output_path, panjang_path);

    if (!read_input_file(h, input_path))
    {
        huffman_decode_delete(h);
        return NULL;
    }

    if (!parse_map(h))
    {
        huffman_decode_delete(h);
        return NULL;
    }

    if (!alloc_decoded_output(h))
    {
        huffman_decode_delete(h);
        return NULL;
    }

    if (!calc_decoded_output(h))
    {
        huffman_decode_delete(h);
        return NULL;
    }

    return h;
}

void huffman_decode_delete(huffman_decode_handle_t *h)
{
    if (h == NULL)
    {
        return;
    }

    free(h->input_bytes);
    free(h->chara_list);
    free(h->chara_cnt);
    free(h->output_bytes);
    free(h->output_path);

    // struct-nya sendiri juga harus dibebaskan
    free(h);
}

void huffman_decode_print_details(huffman_decode_handle_t *h)
{
    if (h == NULL)
    {
        return;
    }

    size_t data_size = 0;
    if (h->n_bit > 0)
    {
        data_size = (h->output_size * (size_t)h->n_bit + 7) / 8;
    }

    printf("=== Detail Dekompresi Huffman Naif ===\n");
    printf("Ukuran input        : %zu byte\n", h->input_size);
    printf("Path output         : %s\n", h->output_path);
    printf("Jumlah chara unik   : %d\n", h->dist_chara_cnt);
    printf("n_bit               : %d bit per chara\n", h->n_bit);
    printf("Ukuran map (header) : %zu byte\n", h->map_size);
    printf("Ukuran data         : %zu byte\n", data_size);
    printf("Ukuran hasil        : %zu byte\n", h->output_size);

    printf("\nTabel kode:\n");
    for (int i = 0; i < h->dist_chara_cnt; i++)
    {
        unsigned char c = (unsigned char)h->chara_list[i];
        char tampil = (c >= 32 && c <= 126) ? (char)c : '.';

        printf("  '%c' (0x%02X) muncul %d kali, kode ", tampil, c, h->chara_cnt[i]);

        // cetak kode i dalam n_bit bit, dari bit paling kiri
        for (int b = h->n_bit - 1; b >= 0; b--)
        {
            printf("%d", (i >> b) & 1);
        }
        printf("\n");
    }
}

bool huffman_decode_out(huffman_decode_handle_t *h)
{
    if (h == NULL || h->output_path == NULL || h->output_bytes == NULL)
    {
        return false;
    }

    FILE *file = fopen(h->output_path, "wb");
    if (file == NULL)
    {
        return false;
    }

    bool sukses = true;

    if (fwrite(h->output_bytes, sizeof(uint8_t), h->output_size, file) != h->output_size)
    {
        sukses = false;
    }

    if (fclose(file) != 0)
    {
        sukses = false;
    }

    return sukses;
}

/* ________[ Implementasi fungsi per tahap ]________ */

bool read_input_file(huffman_decode_handle_t *h, const char *input_path)
{
    if (h == NULL || input_path == NULL)
    {
        return false;
    }

    FILE *file = fopen(input_path, "rb");
    if (file == NULL)
    {
        return false;
    }

    // Cari tahu ukuran file
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    if (file_size < 0)
    {
        fclose(file);
        return false;
    }
    fseek(file, 0, SEEK_SET);

    h->input_size = (size_t)file_size;

    if (h->input_size > 0)
    {
        h->input_bytes = (uint8_t *)malloc(h->input_size * sizeof(uint8_t));
        if (h->input_bytes == NULL)
        {
            fclose(file);
            return false;
        }

        size_t hasil_baca = fread(h->input_bytes, 1, h->input_size, file);
        if (hasil_baca != h->input_size)
        {
            free(h->input_bytes);
            h->input_bytes = NULL;
            fclose(file);
            return false;
        }
    }

    fclose(file);
    return true;
}

bool parse_map(huffman_decode_handle_t *h)
{
    if (h == NULL || h->input_bytes == NULL)
    {
        return false;
    }

    // Minimal harus ada n_bit (1 byte) dan jumlah chara unik (2 byte)
    size_t header_awal = 1 + sizeof(uint16_t);
    if (h->input_size < header_awal)
    {
        return false;
    }

    h->n_bit = (int)h->input_bytes[0];

    uint16_t dist_chara_cnt_16 = 0;
    memcpy(&dist_chara_cnt_16, &h->input_bytes[1], sizeof(uint16_t));
    h->dist_chara_cnt = (int)dist_chara_cnt_16;

    // Satu byte hanya bisa menyimpan 0..255, sedangkan jumlah chara unik
    // maksimal 256. Kalau lebih dari 256, file dianggap rusak.
    if (h->dist_chara_cnt < 0 || h->dist_chara_cnt > 256)
    {
        return false;
    }

    // File kosong: tidak ada chara dan tidak ada data
    if (h->dist_chara_cnt == 0)
    {
        h->chara_list = NULL;
        h->chara_cnt = NULL;
        h->map_size = header_awal;
        h->output_size = 0;
        return true;
    }

    if (h->n_bit < 1 || h->n_bit > 8)
    {
        return false;
    }

    // n_bit harus cukup untuk mewakili semua indeks chara
    if ((1 << h->n_bit) < h->dist_chara_cnt)
    {
        return false;
    }

    size_t map_size = header_awal +
                      (size_t)h->dist_chara_cnt * (1 + sizeof(int));

    if (map_size > h->input_size)
    {
        return false;
    }

    h->map_size = map_size;

    h->chara_list = (char *)malloc(h->dist_chara_cnt * sizeof(char));
    if (h->chara_list == NULL)
    {
        return false;
    }

    h->chara_cnt = (int *)malloc(h->dist_chara_cnt * sizeof(int));
    if (h->chara_cnt == NULL)
    {
        free(h->chara_list);
        h->chara_list = NULL;
        return false;
    }

    size_t pos = header_awal;
    size_t total_chara = 0;

    for (int i = 0; i < h->dist_chara_cnt; i++)
    {
        h->chara_list[i] = (char)h->input_bytes[pos];
        pos += 1;

        memcpy(&h->chara_cnt[i], &h->input_bytes[pos], sizeof(int));
        pos += sizeof(int);

        if (h->chara_cnt[i] < 0)
        {
            free(h->chara_list);
            h->chara_list = NULL;
            free(h->chara_cnt);
            h->chara_cnt = NULL;
            return false;
        }

        total_chara += (size_t)h->chara_cnt[i];
    }

    h->output_size = total_chara;
    return true;
}

bool alloc_decoded_output(huffman_decode_handle_t *h)
{
    if (h == NULL)
    {
        return false;
    }

    // Jaga-jaga supaya tidak malloc(0)
    size_t alloc_size = h->output_size;
    if (alloc_size == 0)
    {
        alloc_size = 1;
    }

    h->output_bytes = (uint8_t *)malloc(alloc_size * sizeof(uint8_t));
    if (h->output_bytes == NULL)
    {
        return false;
    }

    return true;
}

uint8_t read_bitbang(uint8_t *buf, int bit_pos)
{
    int byte_index = bit_pos / 8;
    int bit_index = bit_pos % 8;

    // Bit dibaca dari kiri (MSB dulu), sama seperti saat menulis
    return (uint8_t)((buf[byte_index] >> (7 - bit_index)) & 1);
}

bool calc_decoded_output(huffman_decode_handle_t *h)
{
    if (h == NULL || h->input_bytes == NULL || h->output_bytes == NULL)
    {
        return false;
    }

    if (h->output_size == 0)
    {
        return true;
    }

    if (h->n_bit <= 0)
    {
        return false;
    }

    // Pastikan jumlah byte data cukup
    size_t data_size = (h->output_size * (size_t)h->n_bit + 7) / 8;
    if (h->map_size + data_size > h->input_size)
    {
        return false;
    }

    uint8_t *data = h->input_bytes + h->map_size;
    int bit_pos = 0;

    for (size_t i = 0; i < h->output_size; i++)
    {
        int kode = 0;

        for (int b = 0; b < h->n_bit; b++)
        {
            kode = (kode << 1) | read_bitbang(data, bit_pos);
            bit_pos += 1;
        }

        // Kode harus menunjuk ke chara yang ada di map
        if (kode < 0 || kode >= h->dist_chara_cnt)
        {
            return false;
        }

        h->output_bytes[i] = (uint8_t)h->chara_list[kode];
    }

    return true;
}
