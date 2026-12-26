#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <conio.h>

#define MAX_ITEMS 200
#define MAX_STR 128
#define DATA_FILE "inventory.txt"

typedef struct {
    char kode[32];
    int kategori; // 1..5
    char nama[MAX_STR];
    char deskripsi[MAX_STR];
    double harga;
    int stok;
} Item;

static const char *KATEGORI_LIST[5] = {
    "Semen & Perekat",
    "Besi & Baja",
    "Cat & Finishing",
    "Pipa & Sanitasi",
    "Alat & Perlengkapan"
};

static Item items[MAX_ITEMS];
static int itemCount = 0;

static void clearScreen(void) {
    system("cls");
}

static void pauseEnter(void) {
    printf("\nTekan [Enter] untuk melanjutkan...");
    fflush(stdout);
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static void trimNewline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

static void readLine(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)size, stdin)) {
        buf[0] = '\0';
        return;
    }
    trimNewline(buf);
}

static int readIntRange(const char *prompt, int minVal, int maxVal) {
    char buf[64];
    char *endptr;
    while (1) {
        readLine(prompt, buf, sizeof(buf));
        if (buf[0] == '\0') continue;
        long val = strtol(buf, &endptr, 10);
        if (*endptr == '\0' && val >= minVal && val <= maxVal) {
            return (int)val;
        }
        printf("Input tidak valid! Masukkan angka antara %d - %d.\n", minVal, maxVal);
    }
}

static double readDoubleMin(const char *prompt, double minVal) {
    char buf[64];
    char *endptr;
    while (1) {
        readLine(prompt, buf, sizeof(buf));
        if (buf[0] == '\0') continue;
        double val = strtod(buf, &endptr);
        if (*endptr == '\0' && val >= minVal) {
            return val;
        }
        printf("Input tidak valid! Masukkan angka >= %.0f.\n", minVal);
    }
}

static void replacePipe(char *s) {
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (s[i] == '|') s[i] = '/';
    }
}

static int findItemIndexByKode(const char *kode) {
    for (int i = 0; i < itemCount; i++) {
        if (strcmp(items[i].kode, kode) == 0) {
            return i;
        }
    }
    return -1;
}

static void saveToFile(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (!fp) {
        printf("Gagal menyimpan ke %s!\n", DATA_FILE);
        return;
    }
    for (int i = 0; i < itemCount; i++) {
        fprintf(fp, "%s|%d|%s|%s|%.2f|%d\n",
                items[i].kode,
                items[i].kategori,
                items[i].nama,
                items[i].deskripsi,
                items[i].harga,
                items[i].stok);
    }
    fclose(fp);
}

static void loadFromFile(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (!fp) {
        return;
    }
    itemCount = 0;
    char line[512];
    while (itemCount < MAX_ITEMS && fgets(line, sizeof(line), fp)) {
        trimNewline(line);
        if (line[0] == '\0') continue;

        Item temp;
        char *p1 = strtok(line, "|");
        char *p2 = strtok(NULL, "|");
        char *p3 = strtok(NULL, "|");
        char *p4 = strtok(NULL, "|");
        char *p5 = strtok(NULL, "|");
        char *p6 = strtok(NULL, "|");

        if (!p1 || !p2 || !p3 || !p4 || !p5 || !p6) continue;

        strncpy(temp.kode, p1, sizeof(temp.kode) - 1);
        temp.kode[sizeof(temp.kode) - 1] = '\0';

        temp.kategori = atoi(p2);
        if (temp.kategori < 1 || temp.kategori > 5) temp.kategori = 1;

        strncpy(temp.nama, p3, sizeof(temp.nama) - 1);
        temp.nama[sizeof(temp.nama) - 1] = '\0';

        strncpy(temp.deskripsi, p4, sizeof(temp.deskripsi) - 1);
        temp.deskripsi[sizeof(temp.deskripsi) - 1] = '\0';

        temp.harga = atof(p5);
        temp.stok = atoi(p6);

        items[itemCount++] = temp;
    }
    fclose(fp);
}

static void printKategoriList(void) {
    printf("\nDaftar Kelompok / Kategori:\n");
    for (int i = 0; i < 5; i++) {
        printf("  %d. %s\n", i + 1, KATEGORI_LIST[i]);
    }
}

static void tambahData(void) {
    clearScreen();
    printf("=== TAMBAH DATA INVENTORY ===\n");
    if (itemCount >= MAX_ITEMS) {
        printf("Kapasitas data penuh (%d item).\n", MAX_ITEMS);
        pauseEnter();
        return;
    }

    printKategoriList();
    int kat = readIntRange("\nPilih kelompok (1-5): ", 1, 5);

    char kode[32];
    while (1) {
        readLine("Kode barang (unik, mis. SMN01): ", kode, sizeof(kode));
        replacePipe(kode);
        if (kode[0] == '\0') {
            printf("Kode tidak boleh kosong.\n");
            continue;
        }
        if (findItemIndexByKode(kode) != -1) {
            printf("Kode '%s' sudah terdaftar! Gunakan kode lain.\n", kode);
            continue;
        }
        break;
    }

    Item baru;
    strncpy(baru.kode, kode, sizeof(baru.kode) - 1);
    baru.kode[sizeof(baru.kode) - 1] = '\0';
    baru.kategori = kat;

    readLine("Nama barang: ", baru.nama, sizeof(baru.nama));
    replacePipe(baru.nama);
    if (baru.nama[0] == '\0') strcpy(baru.nama, "Tanpa Nama");

    readLine("Deskripsi barang: ", baru.deskripsi, sizeof(baru.deskripsi));
    replacePipe(baru.deskripsi);
    if (baru.deskripsi[0] == '\0') strcpy(baru.deskripsi, "-");

    baru.harga = readDoubleMin("Harga (Rp): ", 0.0);
    baru.stok = readIntRange("Stok awal: ", 0, 1000000);

    items[itemCount++] = baru;
    saveToFile();

    printf("\n[OK] Data '%s' berhasil ditambahkan ke kelompok '%s'.\n",
           baru.nama, KATEGORI_LIST[baru.kategori - 1]);
    pauseEnter();
}

static void ubahData(void) {
    clearScreen();
    printf("=== UBAH DATA INVENTORY ===\n");
    if (itemCount == 0) {
        printf("Belum ada data untuk diubah.\n");
        pauseEnter();
        return;
    }

    char kode[32];
    readLine("Masukkan kode barang yang ingin diubah: ", kode, sizeof(kode));
    int idx = findItemIndexByKode(kode);
    if (idx == -1) {
        printf("Data dengan kode '%s' tidak ditemukan.\n", kode);
        pauseEnter();
        return;
    }

    Item *it = &items[idx];
    printf("\nData saat ini:\n");
    printf("  Kode      : %s\n", it->kode);
    printf("  Kelompok  : %d - %s\n", it->kategori, KATEGORI_LIST[it->kategori - 1]);
    printf("  Nama      : %s\n", it->nama);
    printf("  Deskripsi : %s\n", it->deskripsi);
    printf("  Harga     : Rp %.2f\n", it->harga);
    printf("  Stok      : %d\n", it->stok);

    printf("\nPilih bagian yang ingin diubah:\n");
    printf("  1. Nama barang\n");
    printf("  2. Deskripsi barang\n");
    printf("  3. Harga barang\n");
    printf("  4. Kelompok / Kategori\n");
    printf("  5. Stok\n");
    printf("  6. Ubah semua (Nama, Deskripsi, Harga, Kelompok, Stok)\n");
    printf("  0. Batal\n");

    int pil = readIntRange("Pilihan: ", 0, 6);
    char buf[MAX_STR];

    switch (pil) {
        case 1:
            readLine("Nama baru: ", buf, sizeof(buf));
            replacePipe(buf);
            if (buf[0] != '\0') strcpy(it->nama, buf);
            break;
        case 2:
            readLine("Deskripsi baru: ", buf, sizeof(buf));
            replacePipe(buf);
            if (buf[0] != '\0') strcpy(it->deskripsi, buf);
            break;
        case 3:
            it->harga = readDoubleMin("Harga baru (Rp): ", 0.0);
            break;
        case 4:
            printKategoriList();
            it->kategori = readIntRange("Kelompok baru (1-5): ", 1, 5);
            break;
        case 5:
            it->stok = readIntRange("Stok baru: ", 0, 1000000);
            break;
        case 6:
            readLine("Nama baru: ", buf, sizeof(buf));
            replacePipe(buf);
            if (buf[0] != '\0') strcpy(it->nama, buf);

            readLine("Deskripsi baru: ", buf, sizeof(buf));
            replacePipe(buf);
            if (buf[0] != '\0') strcpy(it->deskripsi, buf);

            it->harga = readDoubleMin("Harga baru (Rp): ", 0.0);
            printKategoriList();
            it->kategori = readIntRange("Kelompok baru (1-5): ", 1, 5);
            it->stok = readIntRange("Stok baru: ", 0, 1000000);
            break;
        case 0:
            printf("Perubahan dibatalkan.\n");
            pauseEnter();
            return;
    }

    saveToFile();
    printf("\n[OK] Data '%s' berhasil diperbarui.\n", it->kode);
    pauseEnter();
}

static void hapusData(void) {
    clearScreen();
    printf("=== HAPUS DATA INVENTORY ===\n");
    if (itemCount == 0) {
        printf("Belum ada data untuk dihapus.\n");
        pauseEnter();
        return;
    }

    char kode[32];
    readLine("Masukkan kode barang yang ingin dihapus: ", kode, sizeof(kode));
    int idx = findItemIndexByKode(kode);
    if (idx == -1) {
        printf("Data dengan kode '%s' tidak ditemukan.\n", kode);
        pauseEnter();
        return;
    }

    printf("\nAkan menghapus: [%s] %s (%s) - Rp %.2f\n",
           items[idx].kode, items[idx].nama,
           KATEGORI_LIST[items[idx].kategori - 1], items[idx].harga);

    char konf[16];
    readLine("Yakin ingin menghapus? (y/n): ", konf, sizeof(konf));
    if (tolower((unsigned char)konf[0]) != 'y') {
        printf("Penghapusan dibatalkan.\n");
        pauseEnter();
        return;
    }

    for (int i = idx; i < itemCount - 1; i++) {
        items[i] = items[i + 1];
    }
    itemCount--;
    saveToFile();

    printf("\n[OK] Data '%s' berhasil dihapus.\n", kode);
    pauseEnter();
}

static void tampilkanData(void) {
    clearScreen();
    printf("=== DAFTAR INVENTORY PER KELOMPOK ===\n\n");
    if (itemCount == 0) {
        printf("Data masih kosong.\n");
        pauseEnter();
        return;
    }

    int totalTampil = 0;
    for (int k = 1; k <= 5; k++) {
        printf("------------------------------------------------------------\n");
        printf("Kelompok %d: %s\n", k, KATEGORI_LIST[k - 1]);
        printf("------------------------------------------------------------\n");

        int countKat = 0;
        for (int i = 0; i < itemCount; i++) {
            if (items[i].kategori == k) {
                countKat++;
                totalTampil++;
                printf("  %d. [%s] %s | Rp %.2f | Stok: %d\n",
                       countKat, items[i].kode, items[i].nama,
                       items[i].harga, items[i].stok);
                printf("     Deskripsi: %s\n", items[i].deskripsi);
            }
        }
        if (countKat == 0) {
            printf("  (Belum ada data pada kelompok ini)\n");
        }
        printf("\n");
    }

    printf("Total keseluruhan item: %d\n", totalTampil);
    pauseEnter();
}

static void drawMainMenu(int selected) {
    const char *labels[5] = {
        "(T)ambah Data",
        "(U)bah Data",
        "(H)apus Data",
        "Tampi(I)kan Data",
        "(K)eluar"
    };

    clearScreen();
    printf("=== INVENTORY TOKO BANGUNAN ===\n");
    printf("Navigasi: [Panah Atas/Bawah] + [Enter], atau tekan huruf T/U/H/I/K\n\n");
    for (int i = 0; i < 5; i++) {
        printf("  %c %s\n", (i == selected) ? '>' : ' ', labels[i]);
    }
}

static int indexFromHotkey(int ch) {
    switch (toupper((unsigned char)ch)) {
        case 'T': return 0;
        case 'U': return 1;
        case 'H': return 2;
        case 'I': return 3;
        case 'K': return 4;
        default:  return -1;
    }
}

int main(void) {
    loadFromFile();

    int selected = 0;
    while (1) {
        drawMainMenu(selected);

        int ch = _getch();
        int chosen = -1;

        if (ch == 0 || ch == 224) {
            int ext = _getch();
            if (ext == 72) {
                selected = (selected + 4) % 5;
            } else if (ext == 80) {
                selected = (selected + 1) % 5;
            }
            continue;
        }

        if (ch == '\r' || ch == '\n') {
            chosen = selected;
        } else {
            int hk = indexFromHotkey(ch);
            if (hk != -1) {
                selected = hk;
                chosen = hk;
            }
        }

        if (chosen == -1) continue;

        switch (chosen) {
            case 0: tambahData(); break;
            case 1: ubahData(); break;
            case 2: hapusData(); break;
            case 3: tampilkanData(); break;
            case 4:
                saveToFile();
                clearScreen();
                printf("Data tersimpan ke %s. Sampai jumpa!\n", DATA_FILE);
                return 0;
        }
    }
}