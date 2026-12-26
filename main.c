#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>

#define maks 200
#define file_data "inventory.txt"

struct barang {
    char kelompok[20];
    char nama[60];
    char deskripsi[120];
    int harga;
};

char *list_kelompok[5] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
struct barang data_barang[maks];
int jml_barang = 0;

int input_teks(char teks[], int maks_char) {
    int i = 0;
    while(1) {
        int tombol = getch();
        if(tombol == 0 || tombol == 224) {
            getch();
            continue;
        }
        if(tombol == 27) { // esc
            return 0;
        }
        if(tombol == 13 && i > 0) {
            teks[i] = '\0';
            printf("\n");
            return 1;
        }
        if(tombol == 8 && i > 0) {
            i--;
            printf("\b \b");
        } else if(tombol >= 32 && tombol <= 126 && tombol != '|' && i < maks_char - 1) {
            teks[i] = tombol;
            i++;
            printf("%c", tombol);
        }
    }
}

int input_angka(int *angka) {
    char buf[15];
    int i = 0;
    while(1) {
        int tombol = getch();
        if(tombol == 0 || tombol == 224) {
            getch();
            continue;
        }
        if(tombol == 27) {
            return 0;
        }
        if(tombol == 13 && i > 0) {
            buf[i] = '\0';
            *angka = atoi(buf);
            printf("\n");
            return 1;
        }
        if(tombol == 8 && i > 0) {
            i--;
            printf("\b \b");
        } else if(tombol >= '0' && tombol <= '9' && i < 10) {
            buf[i] = tombol;
            i++;
            printf("%c", tombol);
        }
    }
}

void jeda_kembali() {
    printf("\nTekan ESC atau tombol apa saja untuk kembali...");
    int tombol = getch();
    if(tombol == 0 || tombol == 224) {
        getch();
    }
}

void baca_file() {
    FILE *fp = fopen(file_data, "r");
    jml_barang = 0;

    if(fp == NULL) {
        fp = fopen(file_data, "w");
        if(fp != NULL) {
            fclose(fp);
        }
        return;
    }

    while(jml_barang < maks &&
          fscanf(fp, " %[^|]|%[^|]|%[^|]|%d\n",
            data_barang[jml_barang].kelompok,
            data_barang[jml_barang].nama,
            data_barang[jml_barang].deskripsi,
            &data_barang[jml_barang].harga) == 4) {
        jml_barang++;
    }
    fclose(fp);
}

void simpan_file() {
    FILE *fp = fopen(file_data, "w");
    if(fp == NULL) {
        printf("Gagal membuka file %s\n", file_data);
        return;
    }

    for(int i = 0; i < jml_barang; i++) {
        fprintf(fp, "%s|%s|%s|%d\n",
            data_barang[i].kelompok,
            data_barang[i].nama,
            data_barang[i].deskripsi,
            data_barang[i].harga);
    }
    fclose(fp);
}

void tampil_baris(char nama_brg[], char ket[], int hrg) {
    int panjang = strlen(ket);
    int posisi = 0;
    int baris_awal = 1;
    char potong[37];

    while(posisi < panjang || baris_awal) {
        int j = 0;
        while(j < 36 && posisi + j < panjang) {
            potong[j] = ket[posisi + j];
            j++;
        }
        potong[j] = '\0';

        if(baris_awal) {
            printf("| %-24.24s | %-36s | Rp%-9d |\n", nama_brg, potong, hrg);
            baris_awal = 0;
        } else {
            printf("| %-24s | %-36s | %-11s |\n", "", potong, "");
        }
        posisi += 36;
    }
}

void tabel_nomor() {
    printf("---------------------------------------------------------------------------------------\n");
    printf("| %-3s | %-10s | %-24s | %-28s | %-11s |\n", "No", "Kelompok", "Nama Barang", "Deskripsi", "Harga");
    printf("---------------------------------------------------------------------------------------\n");
    for(int i = 0; i < jml_barang; i++) {
        printf("| %-3d | %-10s | %-24.24s | %-28.28s | Rp%-9d |\n",
            i + 1, data_barang[i].kelompok, data_barang[i].nama,
            data_barang[i].deskripsi, data_barang[i].harga);
    }
    printf("---------------------------------------------------------------------------------------\n");
}

void tambah_barang() {
    system("cls");
    printf("TAMBAH DATA BARANG\n\n");

    if(jml_barang >= maks) {
        printf("Data penuh.\n");
        jeda_kembali();
        return;
    }

    for(int i = 0; i < 5; i++) {
        printf("%d. %s\n", i + 1, list_kelompok[i]);
    }

    int pilih_kel;
    do {
        printf("Pilih kelompok (1-5): ");
        if(!input_angka(&pilih_kel)) {
            return;
        }
    } while(pilih_kel < 1 || pilih_kel > 5);

    struct barang item_baru;
    strcpy(item_baru.kelompok, list_kelompok[pilih_kel - 1]);

    printf("Nama barang: ");
    if(!input_teks(item_baru.nama, 60)) {
        return;
    }

    printf("Deskripsi: ");
    if(!input_teks(item_baru.deskripsi, 120)) {
        return;
    }

    printf("Harga (Rp): ");
    if(!input_angka(&item_baru.harga)) {
        return;
    }

    data_barang[jml_barang] = item_baru;
    jml_barang++;
    simpan_file();

    printf("\nData berhasil ditambahkan.\n");
    jeda_kembali();
}

void ubah_barang() {
    system("cls");
    printf("UBAH DATA BARANG\n\n");

    if(jml_barang == 0) {
        printf("Belum ada data.\n");
        jeda_kembali();
        return;
    }

    tabel_nomor();

    int nomor;
    do {
        printf("\nNomor barang yang diubah: ");
        if(!input_angka(&nomor)) {
            return;
        }
    } while(nomor < 1 || nomor > jml_barang);

    int idx = nomor - 1;
    printf("\nTerpilih: [%s] %s - Rp%d\n", data_barang[idx].kelompok, data_barang[idx].nama, data_barang[idx].harga);
    printf("1. Nama\n");
    printf("2. Deskripsi\n");
    printf("3. Harga\n");

    int pilih_ubah;
    do {
        printf("Pilihan (1-3): ");
        if(!input_angka(&pilih_ubah)) {
            return;
        }
    } while(pilih_ubah < 1 || pilih_ubah > 3);

    if(pilih_ubah == 1) {
        printf("Nama baru: ");
        if(!input_teks(data_barang[idx].nama, 60)) {
            return;
        }
    } else if(pilih_ubah == 2) {
        printf("Deskripsi baru: ");
        if(!input_teks(data_barang[idx].deskripsi, 120)) {
            return;
        }
    } else {
        printf("Harga baru: ");
        if(!input_angka(&data_barang[idx].harga)) {
            return;
        }
    }

    simpan_file();
    printf("\nData berhasil diubah.\n");
    jeda_kembali();
}

void hapus_barang() {
    system("cls");
    printf("HAPUS DATA BARANG\n\n");

    if(jml_barang == 0) {
        printf("Belum ada data.\n");
        jeda_kembali();
        return;
    }

    tabel_nomor();

    int nomor;
    do {
        printf("\nNomor barang yang dihapus: ");
        if(!input_angka(&nomor)) {
            return;
        }
    } while(nomor < 1 || nomor > jml_barang);

    int idx = nomor - 1;
    printf("\nHapus '%s' (%s)? (Y/N): ", data_barang[idx].nama, data_barang[idx].kelompok);
    int konfirmasi = getch();
    if(konfirmasi == 27) {
        return;
    }
    printf("%c\n", konfirmasi);

    if(konfirmasi == 'y' || konfirmasi == 'Y') {
        for(int i = idx; i < jml_barang - 1; i++) {
            data_barang[i] = data_barang[i + 1];
        }
        jml_barang--;
        simpan_file();
        printf("\nData berhasil dihapus.\n");
    } else {
        printf("\nDibatalkan.\n");
    }
    jeda_kembali();
}

void tampil_semua() {
    system("cls");
    printf("DAFTAR INVENTORI PER KELOMPOK\n");

    if(jml_barang == 0) {
        printf("\nBelum ada data.\n");
        jeda_kembali();
        return;
    }

    for(int k = 0; k < 5; k++) {
        printf("\nKelompok: %s\n", list_kelompok[k]);
        printf("+--------------------------+--------------------------------------+-------------+\n");
        printf("| %-24s | %-36s | %-11s |\n", "Nama Barang", "Deskripsi", "Harga");
        printf("+--------------------------+--------------------------------------+-------------+\n");

        int ketemu = 0;
        for(int i = 0; i < jml_barang; i++) {
            if(strcmp(data_barang[i].kelompok, list_kelompok[k]) == 0) {
                tampil_baris(data_barang[i].nama, data_barang[i].deskripsi, data_barang[i].harga);
                ketemu = 1;
            }
        }
        if(!ketemu) {
            printf("| %-77s |\n", "(Belum ada barang)");
        }
        printf("+--------------------------+--------------------------------------+-------------+\n");
    }

    jeda_kembali();
}

void tampil_menu(int posisi) {
    char *menu[5] = {"Tambah Data", "Ubah Data", "Hapus Data", "Tampilkan Data", "Keluar"};
    char *shortcut[5] = {"[T]", "[U]", "[H]", "[I]", "[K]"};

    system("cls");
    printf("========================================\n");
    printf("       INVENTORI TOKO BANGUNAN\n");
    printf("========================================\n");
    for(int i = 0; i < 5; i++) {
        if(i == posisi) {
            printf(">  %-20s Tekan %s\n", menu[i], shortcut[i]);
        } else {
            printf("  %-20s Tekan %s\n", menu[i], shortcut[i]);
        }
    }
    printf("----------------------------------------\n");
    printf("Total barang: %d\n", jml_barang);
}

int main() {
    baca_file();
    int posisi = 0;
    int ulang = 1;

    while(ulang) {
        tampil_menu(posisi);
        int tekan = getch();

        if(tekan == 0 || tekan == 224) {
            tekan = getch();
            if(tekan == 72) { // panah atas
                posisi--;
                if(posisi < 0) {
                    posisi = 4;
                }
            } else if(tekan == 80) { // panah bawah
                posisi++;
                if(posisi > 4) {
                    posisi = 0;
                }
            }
        } else if(tekan == 13) {
            if(posisi == 0) {
                tambah_barang();
            } else if(posisi == 1) {
                ubah_barang();
            } else if(posisi == 2) {
                hapus_barang();
            } else if(posisi == 3) {
                tampil_semua();
            } else {
                ulang = 0;
            }
        } else if(tekan == 't' || tekan == 'T') {
            posisi = 0;
            tambah_barang();
        } else if(tekan == 'u' || tekan == 'U') {
            posisi = 1;
            ubah_barang();
        } else if(tekan == 'h' || tekan == 'H') {
            posisi = 2;
            hapus_barang();
        } else if(tekan == 'i' || tekan == 'I') {
            posisi = 3;
            tampil_semua();
        } else if(tekan == 'k' || tekan == 'K') {
            ulang = 0;
        }
    }

    system("cls");
    printf("Program selesai. Terima kasih!\n");
    return 0;
}
