#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TRANSAKSI 1000
#define MAX_DESKRIPSI 100
#define MAX_NAMA 50

typedef struct {
    char tanggal[11];
    char deskripsi[MAX_DESKRIPSI];
    double jumlah;
    int tipe;
} Transaksi;

Transaksi transaksi[MAX_TRANSAKSI];
int jumlahTransaksi = 0;
char namaPengguna[MAX_NAMA] = "";

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int isValidDate(const char *date) {
    if (strlen(date) != 10) return 0;
    if (date[4] != '-' || date[7] != '-') return 0;
    
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)date[i])) return 0;
    }
    
    return 1;
}

void cleanString(char *str) {
    int i, j = 0;
    for (i = 0; str[i] != '\0'; i++) {
        if ((unsigned char)str[i] >= 32 && (unsigned char)str[i] <= 126) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

void tampilkanMenu() {
    printf("\n=== APLIKASI MANAJEMEN KEUANGAN ===\n");
    if (strlen(namaPengguna) > 0) {
        printf("Pengguna: %s\n", namaPengguna);
    }
    printf("1. Input Transaksi Baru\n");
    printf("2. Tampilkan Riwayat Transaksi\n");
    printf("3. Tampilkan Saldo\n");
    printf("4. Ganti Nama Pengguna\n");
    printf("5. Keluar\n");
    printf("Pilih menu (1-5): ");
}

void inputNamaPengguna() {
    printf("\n--- Input Nama Pengguna ---\n");
    printf("Masukkan nama pengguna (maksimal %d karakter): ", MAX_NAMA - 1);
    
    fgets(namaPengguna, sizeof(namaPengguna), stdin);
    namaPengguna[strcspn(namaPengguna, "\n")] = 0;
    
    cleanString(namaPengguna);
    
    if (strlen(namaPengguna) == 0) {
        strcpy(namaPengguna, "Pengguna");
        printf("Menggunakan nama default: %s\n", namaPengguna);
    } else {
        printf("Nama pengguna berhasil disimpan: %s\n", namaPengguna);
    }
}

void inputTransaksi() {
    if (jumlahTransaksi >= MAX_TRANSAKSI) {
        printf("Maaf, kapasitas transaksi sudah penuh!\n");
        return;
    }
    
    Transaksi t;
    
    printf("\n--- Input Transaksi Baru ---\n");
    printf("Tanggal [YYYY-MM-DD] (kosongkan untuk hari ini): ");
    
    char inputTanggal[20];
    fgets(inputTanggal, sizeof(inputTanggal), stdin);
    inputTanggal[strcspn(inputTanggal, "\n")] = 0;
    
    if (strlen(inputTanggal) == 0) {
        strcpy(t.tanggal, "2024-01-01");
        printf("Menggunakan tanggal default: %s\n", t.tanggal);
    } else {
        if (isValidDate(inputTanggal)) {
            strcpy(t.tanggal, inputTanggal);
        } else {
            printf("Format tanggal tidak valid! Menggunakan tanggal default.\n");
            strcpy(t.tanggal, "2024-01-01");
        }
    }
    
    printf("Deskripsi: ");
    fgets(t.deskripsi, sizeof(t.deskripsi), stdin);
    t.deskripsi[strcspn(t.deskripsi, "\n")] = 0;
    
    cleanString(t.deskripsi);
    
    printf("Jumlah uang: ");
    char inputJumlah[20];
    fgets(inputJumlah, sizeof(inputJumlah), stdin);
    t.jumlah = atof(inputJumlah);
    
    while (t.jumlah <= 0) {
        printf("Jumlah harus lebih dari 0! Masukkan lagi: ");
        fgets(inputJumlah, sizeof(inputJumlah), stdin);
        t.jumlah = atof(inputJumlah);
    }
    
    printf("Tipe transaksi (1 = Pemasukan, 0 = Pengeluaran): ");
    char inputTipe[10];
    fgets(inputTipe, sizeof(inputTipe), stdin);
    t.tipe = atoi(inputTipe);
    
    while (t.tipe != 0 && t.tipe != 1) {
        printf("Masukkan 1 untuk Pemasukan atau 0 untuk Pengeluaran: ");
        fgets(inputTipe, sizeof(inputTipe), stdin);
        t.tipe = atoi(inputTipe);
    }
    
    transaksi[jumlahTransaksi] = t;
    jumlahTransaksi++;
    
    printf("Transaksi berhasil ditambahkan!\n");
}

void tampilkanRiwayat() {
    if (jumlahTransaksi == 0) {
        printf("\nBelum ada transaksi yang dicatat.\n");
        return;
    }

    printf("\n=== RIWAYAT TRANSAKSI ===\n");
    printf("===========================================================\n");
    printf("No  Tanggal     Deskripsi                      Tipe           Jumlah\n");
    printf("===========================================================\n");

    for (int i = 0; i < jumlahTransaksi; i++) {
        char tipeStr[12];
        if (transaksi[i].tipe == 1) {
            strcpy(tipeStr, "Pemasukan");
        } else {
            strcpy(tipeStr, "Pengeluaran");
        }
        
        char descDisplay[31];
        strncpy(descDisplay, transaksi[i].deskripsi, 30);
        descDisplay[30] = '\0';
        
        printf("%-3d %-11s %-30s %-12s %12.2f\n", 
               i + 1,
               transaksi[i].tanggal,
               descDisplay,
               tipeStr,
               transaksi[i].jumlah);
    }
    printf("===========================================================\n");
}

void tampilkanSaldo() {
    double totalPemasukan = 0;
    double totalPengeluaran = 0;
    
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (transaksi[i].tipe == 1) {
            totalPemasukan += transaksi[i].jumlah;
        } else {
            totalPengeluaran += transaksi[i].jumlah;
        }
    }
    
    double saldo = totalPemasukan - totalPengeluaran;
    
    printf("\n=== SALDO KEUANGAN ===\n");
    printf("Total Pemasukan  : Rp %12.2f\n", totalPemasukan);
    printf("Total Pengeluaran: Rp %12.2f\n", totalPengeluaran);
    printf("--------------------------------------------\n");
    printf("Saldo Akhir      : Rp %12.2f\n", saldo);
    
    if (saldo > 0) {
        printf("Status: Saldo positif (+)\n");
    } else if (saldo < 0) {
        printf("Status: Saldo negatif (-)\n");
    } else {
        printf("Status: Saldo netral (0)\n");
    }
}

int main() {
    int pilihan;
    
    printf("=== APLIKASI MANAJEMEN KEUANGAN SEDERHANA ===\n");
    
    inputNamaPengguna();
    
    do {
        tampilkanMenu();
        if (scanf("%d", &pilihan) != 1) {
            clearBuffer();
            printf("Input tidak valid. Silakan pilih 1-5.\n");
            continue;
        }
        clearBuffer();
        
        switch (pilihan) {
            case 1:
                inputTransaksi();
                break;
            case 2:
                tampilkanRiwayat();
                break;
            case 3:
                tampilkanSaldo();
                break;
            case 4:
                inputNamaPengguna();
                break;
            case 5:
                printf("Terima kasih telah menggunakan aplikasi, %s!\n", namaPengguna);
                break;
            default:
                printf("Pilihan tidak valid! Silakan pilih 1-5.\n");
        }
        
    } while (pilihan != 5);
    
    return 0;
}