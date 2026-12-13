#include <stdio.h>
#include <string.h>
#include "huffman.h"
#include "huffman_decode.h"

void print_usage(const char *program)
{
    printf("Cara pakai: %s [-a encode|decode] [-i input_path] [-o output_path]\n", program);
    printf("\n");
    printf("  -a action       encode (default) atau decode\n");
    printf("  -i input_path   file input (default: input.txt)\n");
    printf("  -o output_path  file output (default: output.huff untuk encode,\n");
    printf("                  output.txt untuk decode)\n");
    printf("  -h              tampilkan bantuan ini\n");
    printf("\n");
    printf("Contoh encode: %s -a encode -i ./input.txt -o ./output.huff\n", program);
    printf("Contoh decode: %s -a decode -i ./output.huff -o ./hasil.txt\n", program);
}

int main(int argc, char *argv[])
{
    const char *action = "encode";
    const char *input_path = "input.txt";
    const char *output_path = NULL;

    // Baca argumen dari command line
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-a") == 0)
        {
            if (i + 1 >= argc)
            {
                printf("Error: -a butuh action (encode/decode)\n");
                print_usage(argv[0]);
                return 1;
            }

            i += 1;
            action = argv[i];
        }
        else if (strcmp(argv[i], "-i") == 0)
        {
            if (i + 1 >= argc)
            {
                printf("Error: -i butuh path input\n");
                print_usage(argv[0]);
                return 1;
            }

            i += 1;
            input_path = argv[i];
        }
        else if (strcmp(argv[i], "-o") == 0)
        {
            if (i + 1 >= argc)
            {
                printf("Error: -o butuh path output\n");
                print_usage(argv[0]);
                return 1;
            }

            i += 1;
            output_path = argv[i];
        }
        else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0)
        {
            print_usage(argv[0]);
            return 0;
        }
        else
        {
            printf("Error: argumen tidak dikenal: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }

    // Cek action yang dipilih
    if (strcmp(action, "encode") != 0 && strcmp(action, "decode") != 0)
    {
        printf("Error: action harus 'encode' atau 'decode'\n");
        print_usage(argv[0]);
        return 1;
    }

    // Default output tergantung action
    if (output_path == NULL)
    {
        if (strcmp(action, "decode") == 0)
        {
            output_path = "output.txt";
        }
        else
        {
            output_path = "output.huff";
        }
    }

    printf("Aksi   : %s\n", action);
    printf("Input  : %s\n", input_path);
    printf("Output : %s\n\n", output_path);

    bool sukses = false;

    if (strcmp(action, "encode") == 0)
    {
        huffman_handle_t *h = huffman_new(input_path, output_path);
        if (h == NULL)
        {
            printf("Error: gagal membaca/memproses input '%s'\n", input_path);
            return 1;
        }

        huffman_print_details(h);
        sukses = huffman_out(h);
        huffman_delete(h);
    }
    else
    {
        huffman_decode_handle_t *h = huffman_decode_new(input_path, output_path);
        if (h == NULL)
        {
            printf("Error: gagal membaca/memproses input '%s'\n", input_path);
            return 1;
        }

        huffman_decode_print_details(h);
        sukses = huffman_decode_out(h);
        huffman_decode_delete(h);
    }

    if (!sukses)
    {
        printf("Error: gagal menulis output ke '%s'\n", output_path);
        return 1;
    }

    printf("\nOutput berhasil ditulis ke '%s'\n", output_path);
    return 0;
}
