#include "huffman.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

/* ________[ Deklarasi fungsi per tahap ]________ */

// Step 0:  Membaca dan menyimpan data input dari path
bool read_file(huffman_handle_t *h, const char *input_path);

// Step 1:  Menginisiasi data.
//          - berapa banyak huruf berbeda (distinct characters) dari input
//          - menentukan sistem bit n_bit
//          - alokasi chara_list, chara_cnt,
bool init_dist_chara(huffman_handle_t *h);

// Step 2:  Memetakan chara ke bit yang baru
int map_chara_to_huffman_bits(huffman_handle_t *h, char x);

// Step 3: Alokasi memori output, ukuran pasti kelipatan 1 byte meski sistem tidak 8-bit
bool alloc_output(huffman_handle_t *h);

// Step 4:  Helper bitbang
void insert_bitbang(uint8_t *buf, uint8_t in, int bit_pos);

// Step 5:  Menghasilkan bit output
void calc_output(huffman_handle_t *h);

/* ________[ Implementasi fungsi publik ]________ */

huffman_handle_t *huffman_new(const char *input_path, const char *output_path)
{
    if (input_path == NULL || output_path == NULL)
    {
        return NULL;
    }

    // calloc supaya semua isi struct awalnya 0 / NULL
    huffman_handle_t *h = (huffman_handle_t *)calloc(1, sizeof(huffman_handle_t));
    if (h == NULL)
    {
        return NULL;
    }

    // Simpan salinan output_path, jangan simpan pointer argv langsung
    size_t panjang_path = strlen(output_path) + 1;
    h->output_path = (char *)malloc(panjang_path * sizeof(char));
    if (h->output_path == NULL)
    {
        huffman_delete(h);
        return NULL;
    }
    memcpy(h->output_path, output_path, panjang_path);

    if (!read_file(h, input_path))
    {
        huffman_delete(h);
        return NULL;
    }

    if (!init_dist_chara(h))
    {
        huffman_delete(h);
        return NULL;
    }

    if (!alloc_output(h))
    {
        huffman_delete(h);
        return NULL;
    }

    calc_output(h);

    return h;
}

void huffman_delete(huffman_handle_t *h)
{
    if (h == NULL)
    {
        return;
    }

    free(h->input_bytes);
    free(h->chara_list);
    free(h->chara_cnt);
    free(h->output_bytes);
    free(h->output_map_bytes);
    free(h->output_path);

    // struct-nya sendiri juga harus dibebaskan
    free(h);
}

void huffman_print_details(huffman_handle_t *h)
{
    if (h == NULL)
    {
        return;
    }

    printf("=== Detail Huffman Naif ===\n");
    printf("Ukuran input        : %zu byte\n", h->input_size);
    printf("Path output         : %s\n", h->output_path);
    printf("Jumlah chara unik   : %d\n", h->dist_chara_cnt);
    printf("n_bit               : %d bit per chara\n", h->n_bit);
    printf("Ukuran output       : %zu byte\n", h->output_size);
    printf("Ukuran map (header) : %zu byte\n", h->output_map_size);

    if (h->input_size > 0)
    {
        double rasio = ((double)h->output_size / (double)h->input_size) * 100.0;
        printf("Rasio output/input  : %.2f%%\n", rasio);
    }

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

bool huffman_out(huffman_handle_t *h)
{
    if (h == NULL || h->output_path == NULL ||
        h->output_bytes == NULL || h->output_map_bytes == NULL)
    {
        return false;
    }

    FILE *file = fopen(h->output_path, "wb");
    if (file == NULL)
    {
        return false;
    }

    bool sukses = true;

    // Isi file output: map/header dulu, baru data bit hasil kompresi
    if (fwrite(h->output_map_bytes, sizeof(uint8_t), h->output_map_size, file) != h->output_map_size)
    {
        sukses = false;
    }

    if (sukses && fwrite(h->output_bytes, sizeof(uint8_t), h->output_size, file) != h->output_size)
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

bool read_file(huffman_handle_t *h, const char *input_path)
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

    // File kosong tetap boleh, nanti output-nya juga kosong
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

bool init_dist_chara(huffman_handle_t *h)
{
    if (h == NULL)
    {
        return false;
    }

    // Kalau file kosong tidak ada chara yang bisa dihitung
    if (h->input_size == 0)
    {
        h->dist_chara_cnt = 0;
        h->chara_list = NULL;
        h->chara_cnt = NULL;
        h->n_bit = 0;
        return true;
    }

    // Alokasikan buffer sementara untuk dist chara sebesar input file
    // (paling banyak jumlah chara unik = jumlah byte input)
    int dist_chara_cursor = 0;

    char *dist_chara_list = (char *)malloc(h->input_size * sizeof(char));
    if (dist_chara_list == NULL)
    {
        return false;
    }

    // calloc supaya semua counter mulai dari 0
    int *dist_chara_cnt = (int *)calloc(h->input_size, sizeof(int));
    if (dist_chara_cnt == NULL)
    {
        free(dist_chara_list);
        return false;
    }

    // Loop ke semua character di dalam input_bytes
    for (size_t i = 0; i < h->input_size; i++)
    {
        bool sudah_ada = false;

        // Cek apakah character ini sudah tersimpan di dist_chara_list
        for (int j = 0; j < dist_chara_cursor; j++)
        {
            if ((uint8_t)dist_chara_list[j] == h->input_bytes[i])
            {
                dist_chara_cnt[j] += 1;
                sudah_ada = true;
                break;
            }
        }

        // Kalau belum ada, tambahkan sebagai chara baru
        if (sudah_ada == false)
        {
            dist_chara_list[dist_chara_cursor] = (char)h->input_bytes[i];
            dist_chara_cnt[dist_chara_cursor] = 1;
            dist_chara_cursor += 1;
        }
    }

    // Alokasi data berdasarkan hasil perhitungan yang didapat
    h->dist_chara_cnt = dist_chara_cursor;

    h->chara_list = (char *)malloc(h->dist_chara_cnt * sizeof(char));
    if (h->chara_list == NULL)
    {
        free(dist_chara_cnt);
        free(dist_chara_list);
        return false;
    }

    h->chara_cnt = (int *)malloc(h->dist_chara_cnt * sizeof(int));
    if (h->chara_cnt == NULL)
    {
        free(h->chara_list);
        h->chara_list = NULL;
        free(dist_chara_cnt);
        free(dist_chara_list);
        return false;
    }

    // Copy data ke handle
    memcpy(h->chara_list, dist_chara_list, h->dist_chara_cnt * sizeof(char));
    memcpy(h->chara_cnt, dist_chara_cnt, h->dist_chara_cnt * sizeof(int));

    // Bebaskan memori sementara
    free(dist_chara_list);
    free(dist_chara_cnt);

    // Menghitung n-bit
    // Kalau cuma ada 1 chara unik, butuh minimal 1 bit supaya output tetap punya ukuran
    if (h->dist_chara_cnt <= 1)
    {
        h->n_bit = 1;
    }
    else
    {
        h->n_bit = (int)ceil(log2((double)h->dist_chara_cnt));
    }

    return true;
}

int map_chara_to_huffman_bits(huffman_handle_t *h, char x)
{
    if (h == NULL || h->chara_list == NULL)
    {
        return -1;
    }

    // Loop seluruh list chara hingga ketemu, return indeksnya
    for (int i = 0; i < h->dist_chara_cnt; i++)
    {
        if (h->chara_list[i] == x)
        {
            return i;
        }
    }

    // Tidak ketemu
    return -1;
}

bool alloc_output(huffman_handle_t *h)
{
    if (h == NULL)
    {
        return false;
    }

    // Total bit = jumlah byte input * n_bit, lalu dibulatkan ke atas per byte
    size_t total_bit = h->input_size * (size_t)h->n_bit;
    size_t output_size = (total_bit + 7) / 8;

    // Jaga-jaga supaya tidak malloc(0)
    if (output_size == 0)
    {
        output_size = 1;
    }

    h->output_size = output_size;
    h->output_bytes = (uint8_t *)calloc(output_size, sizeof(uint8_t));
    if (h->output_bytes == NULL)
    {
        return false;
    }

    // Map/header disimpan di output_map_bytes
    // Format: [n_bit 1 byte][jumlah chara unik 2 byte]
    //         lalu untuk tiap chara: [char 1 byte][count sizeof(int) byte]
    size_t map_size = (1 + sizeof(uint16_t)) +
                      (size_t)h->dist_chara_cnt * (1 + sizeof(int));

    h->output_map_size = map_size;
    h->output_map_bytes = (uint8_t *)malloc(map_size);
    if (h->output_map_bytes == NULL)
    {
        free(h->output_bytes);
        h->output_bytes = NULL;
        return false;
    }

    size_t pos = 0;
    h->output_map_bytes[pos] = (uint8_t)h->n_bit;
    pos += 1;

    uint16_t dist_chara_cnt_16 = (uint16_t)h->dist_chara_cnt;
    memcpy(&h->output_map_bytes[pos], &dist_chara_cnt_16, sizeof(uint16_t));
    pos += sizeof(uint16_t);

    for (int i = 0; i < h->dist_chara_cnt; i++)
    {
        h->output_map_bytes[pos] = (uint8_t)h->chara_list[i];
        pos += 1;

        memcpy(&h->output_map_bytes[pos], &h->chara_cnt[i], sizeof(int));
        pos += sizeof(int);
    }

    return true;
}

void insert_bitbang(uint8_t *buf, uint8_t in, int bit_pos)
{
    int byte_index = bit_pos / 8;
    int bit_index = bit_pos % 8;

    // Bit ditulis dari kiri (MSB dulu)
    uint8_t mask = (uint8_t)(1 << (7 - bit_index));

    if (in != 0)
    {
        buf[byte_index] |= mask;
    }
    else
    {
        buf[byte_index] &= (uint8_t)(~mask);
    }
}

void calc_output(huffman_handle_t *h)
{
    if (h == NULL || h->output_bytes == NULL)
    {
        return;
    }

    int bit_pos = 0;

    for (size_t i = 0; i < h->input_size; i++)
    {
        int kode = map_chara_to_huffman_bits(h, (char)h->input_bytes[i]);

        // Harusnya selalu ketemu karena chara_list diambil dari input
        if (kode < 0)
        {
            continue;
        }

        // Tulis kode sebanyak n_bit, dari bit paling kiri
        for (int b = h->n_bit - 1; b >= 0; b--)
        {
            uint8_t bit = (uint8_t)((kode >> b) & 1);
            insert_bitbang(h->output_bytes, bit, bit_pos);
            bit_pos += 1;
        }
    }
}
