# 🗜️ Kompresi Huffman Naif

> Tugas akhir kompresi data sederhana dalam bahasa C.
> Tanpa sorting, tanpa tree — hanya pemetaan karakter dan operasi bit.

Kompresi **lossless** dengan kode panjang tetap: setiap karakter unik dipetakan
ke indeks sesuai kemunculan pertamanya, lalu indeks ditulis dalam `n_bit` bit.

---

## 📁 Struktur Proyek

| File | Fungsi |
|---|---|
| `huffman.h` / `huffman.c` | Encoder: baca input, hitung karakter, tulis bit |
| `huffman_decode.h` / `huffman_decode.c` | Decoder: baca map, kembalikan data asli |
| `main.c` | CLI `-a`, `-i`, `-o` |
| `input.txt` | Contoh file input |

---

## ⚙️ Compile

```bash
gcc -Wall -Wextra huffman.c huffman_decode.c main.c -lm -o huffman
```

> `-lm` diperlukan karena encoder memakai `ceil()` dan `log2()` dari `math.h`.

---

## 🚀 Cara Pakai

```bash
# Encode (default: input.txt -> output.huff)
./huffman

# Encode eksplisit
./huffman -a encode -i input.txt -o output.huff

# Decode
./huffman -a decode -i output.huff -o hasil.txt

# Bantuan
./huffman -h
```

| Opsi | Arti | Default |
|---|---|---|
| `-a` | `encode` atau `decode` | `encode` |
| `-i` | path file input | `input.txt` |
| `-o` | path file output | `output.huff` (encode), `output.txt` (decode) |
| `-h` | tampilkan bantuan | — |

---

## 🔄 Alur Encoding

```mermaid
flowchart TD
    A([Mulai]) --> B["Baca seluruh file input"]
    B --> C["Kumpulkan karakter unik<br/>dan hitung frekuensinya"]
    C --> D["n_bit = ceil(log2(jumlah unik))<br/>minimal 1 bit"]
    D --> E["Petakan karakter ke indeks<br/>sesuai kemunculan pertama"]
    E --> F["Hitung ukuran output<br/>ceil(N × n_bit / 8)"]
    F --> G["Untuk setiap byte input:<br/>ambil kode indeksnya"]
    G --> H["Tulis n_bit bit, MSB-first"]
    H --> I["Simpan map + data ke .huff"]
    I --> J([Selesai])
```

### Langkah Encoding

1. **Baca input** — `read_file()` menyimpan seluruh isi file ke `input_bytes`.
2. **Hitung karakter unik** — `init_dist_chara()` mengisi `chara_list` dan
   `chara_cnt`. Urutannya mengikuti kemunculan pertama.
3. **Tentukan `n_bit`** — `n_bit = ceil(log2(dist_chara_cnt))`, minimal 1.
4. **Buat map** — indeks ke-`i` di `chara_list` adalah kode Huffman naif untuk
   karakter tersebut. Pencarian dilakukan oleh `map_chara_to_huffman_bits()`.
5. **Siapkan output** — `alloc_output()` menghitung
   `ceil(input_size × n_bit / 8)` byte dan menyusun header map.
6. **Tulis bit** — `calc_output()` memanggil `insert_bitbang()` untuk menulis
   satu bit ke posisi `bit_pos` (MSB-first).
7. **Simpan file** — `huffman_out()` menulis header lalu data ke `output.huff`.

---

## 🔁 Alur Decoding

```mermaid
flowchart TD
    A([Mulai]) --> B["Baca file .huff"]
    B --> C["Baca n_bit dan jumlah karakter unik"]
    C --> D["Baca map: karakter + count"]
    D --> E["Hitung ukuran asli<br/>Σ count"]
    E --> F["Baca n_bit bit per karakter"]
    F --> G["Indeks → karakter dari map"]
    G --> H["Tulis hasil ke file output"]
    H --> I([Selesai])
```

### Langkah Decoding

1. **Baca file** — `read_input_file()` membaca seluruh isi `.huff`.
2. **Parse header** — `parse_map()` mengambil `n_bit`, jumlah karakter unik,
   lalu daftar `char` dan `count`.
3. **Hitung ukuran asli** — `output_size = Σ count`.
4. **Siapkan buffer** — `alloc_decoded_output()` mengalokasikan hasil.
5. **Baca bit** — `read_bitbang()` membaca bit MSB-first satu per satu.
6. **Susun karakter** — `calc_decoded_output()` menggabungkan `n_bit` bit
   menjadi indeks, lalu mengambil karakter dari `chara_list`.
7. **Simpan hasil** — `huffman_decode_out()` menulis data asli ke file output.

---

## 🧩 Format File `.huff`

| Bagian | Ukuran | Isi |
|---|---|---|
| `n_bit` | 1 byte | jumlah bit per karakter |
| `dist_chara_cnt` | 2 byte | jumlah karakter unik |
| Entri map | 1 + 4 byte per karakter | `char` + `count` |
| Data | `ceil(N × n_bit / 8)` byte | bit hasil encoding, MSB-first |

> `N` adalah jumlah karakter pada file asli.
> Angka multi-byte disimpan apa adanya dengan `memcpy()`.

---

## 🧮 Contoh Mini

Input:

```text
BANANA
```

Karakter unik dan kodenya:

| Karakter | Count | Indeks | Kode (2 bit) |
|---|---:|---:|---|
| `B` | 1 | 0 | `00` |
| `A` | 3 | 1 | `01` |
| `N` | 2 | 2 | `10` |

```text
B  A  N  A  N  A
00 01 10 01 10 01
```

Hasil bit:

```text
00011001 1001____  ->  19 90
```

Ukuran output: `ceil(6 × 2 / 8) = 2 byte`.

---

## 💡 Catatan

- Kompresi efektif jika `n_bit < 8`. Jika karakter unik mendekati 256,
  `n_bit` bisa mencapai 8 dan tidak ada penghematan.
- Header map menambah ukuran output, jadi file sangat kecil bisa membengkak.
- Ini **bukan Huffman klasik**: tidak ada pohon dan tidak ada pembobotan
  frekuensi. Panjang kode semua karakter sama.
- File `.huff` lama (format header sebelum penambahan jumlah karakter unik)
  perlu di-encode ulang agar bisa didecode.
