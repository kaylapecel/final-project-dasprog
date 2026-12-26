Sistem Manajemen Inventory Toko Bangunan

Aplikasi konsol berbasis bahasa C untuk mengelola data inventaris toko bangunan. Aplikasi ini mendukung operasi CRUD (Tambah, Ubah, Hapus, Tampilkan) dengan pengelompokan ke dalam 5 kategori barang, navigasi menu menggunakan tombol panah maupun hotkey, serta penyimpanan data permanen ke dalam file teks (`inventory.txt`).

## Daftar File & Fungsinya
* **`main.c`** — Kode sumber utama program yang berisi struktur data `Item`, fungsi baca/simpan file (`loadFromFile` & `saveToFile`), logika CRUD (`tambahData`, `ubahData`, `hapusData`, `tampilkanData`), dan antarmuka navigasi menu utama.
* **`inventory.txt`** — File penyimpanan data inventaris dalam format teks agar data tetap tersimpan meskipun aplikasi ditutup.
* **`README.md`** — Dokumentasi singkat mengenai aplikasi, struktur file, format data, dan panduan penggunaan.

## Format Isi File Data (`inventory.txt`)
Setiap baris merepresentasikan satu barang dengan pemisah karakter pipe (`|`):
```text
kode|kategori|nama|deskripsi|harga|stok

kode: Kode unik barang (contoh: SMN01)

kategori: Angka 1–5 yang merujuk pada kelompok barang:

Semen & Perekat

Besi & Baja

Cat & Finishing

Pipa & Sanitasi

Alat & Perlengkapan

nama: Nama barang

deskripsi: Keterangan singkat barang

harga: Harga barang dalam Rupiah

stok: Jumlah stok barang tersedia

Cara Kompilasi & Menjalankan Aplikasi (Windows)
Buka Command Prompt (CMD) di dalam folder proyek.

Kompilasi file main.c:

DOS
gcc -Wall -Wextra main.c -o inventory.exe
Jalankan aplikasi:

DOS
inventory.exe

Cara Menggunakan Menu:
Gunakan tombol Panah Atas / Bawah lalu tekan Enter, atau tekan langsung huruf hotkey:

T — Tambah Data: Memilih kelompok (1–5), lalu mengisi kode unik, nama, deskripsi, harga, dan stok barang.

U — Ubah Data: Memasukkan kode barang, lalu memilih bagian yang ingin diperbarui (nama, deskripsi, harga, kelompok, stok, atau semua).

H — Hapus Data: Memasukkan kode barang dan mengonfirmasi penghapusan (y/n).

I — Tampilkan Data: Menampilkan seluruh daftar barang dikelompokkan berdasarkan kategori 1–5.

K — Keluar: Menyimpan perubahan terakhir ke inventory.txt dan menutup aplikasi.