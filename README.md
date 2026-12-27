# Aplikasi Manajemen Inventory Toko Bangunan

Final Project Dasar Pemrograman (C) — **Kayla Azzahra Raharjo** 5025261163

## Tentang Aplikasi

Aplikasi yang menggunakan bahasa C untuk pencatatan dan pengelolaan stok barang toko bangunan. Semua data disimpan secara permanen ke dalam file teks (`inventory.txt`) sehingga perubahan tidak hilang ketika aplikasi ditutup.

### Fitur Utama
- **Pengelompokan Barang**: Mendukung 5 kategori material bangunan.
- **Operasi CRUD Lengkap**: Tambah barang baru, perbarui data, hapus barang dengan konfirmasi, dan tampilkan daftar barang per kategori.
- **Navigasi Ganda**: Menu dapat dipilih menggunakan tombol **Panah Atas/Bawah + Enter** maupun **hotkey** (`T`, `U`, `H`, `I`, `K`).
- **Penyimpanan Persisten**: Data otomatis dimuat saat program dibuka dan disimpan ulang setiap kali ada perubahan.

## Struktur & Fungsi File

| Nama File | Peran dalam Program |
| :--- | :--- |
| `main.c` | Kode sumber utama (struktur `Item`, pembacaan/penulisan file, validasi input, navigasi menu, dan fungsi CRUD). |
| `inventory.exe` | File executable hasil kompilasi untuk Windows, siap dijalankan langsung lewat CMD. |
| `inventory.txt` | Media penyimpanan data barang dalam format teks dengan pemisah `|`. |
| `README.md` | Dokumentasi singkat terkait fitur, struktur file, format data, dan cara penggunaan aplikasi. |

## Format Penyimpanan Data (`inventory.txt`)

Setiap baris mewakili **satu barang** yang dipisahkan oleh karakter pipe (`|`) dengan urutan:

```text
kode|kategori|nama|deskripsi|harga|stok
```

Contoh isi satu baris:

```text
SMN01|1|Semen Portland 40kg|Semen serbaguna untuk pondasi dan beton|65000.00|50
```

Keterangan field:
- `kode`: ID unik barang (contoh: `SMN01`, `BSI01`).
- `kategori`: Nomor kelompok barang (`1`–`5`).
- `nama`: Nama barang.
- `deskripsi`: Penjelasan singkat mengenai barang.
- `harga`: Harga barang dalam Rupiah.
- `stok`: Jumlah stok barang yang tersedia.

Daftar kode kelompok (`kategori`):

| Kode | Nama Kelompok |
| :---: | :--- |
| `1` | Semen & Perekat |
| `2` | Besi & Baja |
| `3` | Cat & Finishing |
| `4` | Pipa & Sanitasi |
| `5` | Alat & Perlengkapan |

> Jika `inventory.txt` belum tersedia saat program pertama kali dijalankan, file akan dibuat otomatis ketika data disimpan.

## Panduan Penggunaan

### 1. Kompilasi Program
Pastikan compiler GCC sudah terpasang. Buka **Command Prompt (CMD)** di dalam folder proyek, lalu jalankan:

```text
gcc -Wall -Wextra main.c -o inventory.exe
```

### 2. Menjalankan Aplikasi
Pastikan `inventory.exe` dan `inventory.txt` berada di direktori yang sama, lalu jalankan lewat CMD:

```text
inventory.exe
```

### 3. Daftar Menu & Perintah

| Menu | Hotkey | Keterangan |
| :--- | :---: | :--- |
| `(T)ambah Data` | `T` | Menambahkan barang baru (pilih kategori `1`–`5`, isi kode unik, nama, deskripsi, harga, dan stok). |
| `(U)bah Data` | `U` | Mencari barang berdasarkan kode, lalu memilih field yang ingin diubah (`1`–`5`), ubah semua (`6`), atau batal (`0`). |
| `(H)apus Data` | `H` | Menghapus barang berdasarkan kode dengan konfirmasi `y`/`n`. |
| `Tampi(I)kan Data` | `I` | Menampilkan seluruh data barang yang sudah dikelompokkan ke kategori `1`–`5`. |
| `(K)eluar` | `K` | Menyimpan data terbaru ke `inventory.txt` dan menutup program. |
