#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

// struct

struct User {
    char username[50];
    char password[50];
    char tanggalRegister[30];
};

struct Ranger {
    int id;
    char username[50];
    char nama[100];
    char wilayah[100];
    char tanggalDaftar[30];
};

struct Sampah {
    int id;
    char username[50];
    char nama[100];
    int kategori;
    float berat;
    int poin;
    char tanggalInput[30];
};

struct LaporanLingkungan {
    int id;
    char username[50];
    char lokasiLaporan[100];
    char deskripsiMasalah[200];
    int tingkatKeparahan; // 1=Ringan, 2=Sedang, 3=Parah
    char statusLaporan[30]; // Terlapor / Ditangani / Selesai
    char tanggalLaporan[100];
};

struct Reward {
    char username[50];
    char namaReward[100];
    int poinDigunakan;
    char tanggalDapatkan[30];
};

struct KategoriSampah {
    int id;
    char nama[50];
    int poinPerKg;
};

// color

void green()   { printf("\033[0;32m"); }
void red()     { printf("\033[0;31m"); }
void yellow()  { printf("\033[1;33m"); }
void blue()    { printf("\033[0;34m"); }
void cyan()    { printf("\033[0;36m"); }
void magenta() { printf("\033[0;35m"); }
void reset()   { printf("\033[0m"); }


void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    printf("\nTekan ENTER untuk lanjut...");
    getchar();
    getchar();
}

void loading() {
    printf("\nTunggu dulu");
    for (int i = 0; i < 5; i++) {
        printf(".");
        fflush(stdout);
#ifdef _WIN32
        Sleep(500);
#else
        sleep(1);
#endif
    }
    printf("\n");
}

void getDateTime(char datetime[]) {
    time_t t;
    time(&t);
    strcpy(datetime, ctime(&t));
    datetime[strlen(datetime) - 1] = '\0';
}

void logo() {
    cyan();
    printf("\n");
    printf("  +---------------------------------+\n");
    printf("  |           MARINERANGER          |\n");
    printf("  |   Smart Marine Recycling System |\n");
    printf("  +---------------------------------+\n");
    reset();
}

void tentangKami() {
    clearScreen();
    logo();

    cyan();
    printf("\n  TENTANG KAMI\n");
    printf("  ──────────────────────────\n");
    reset();

    printf("\n  MarineRanger adalah platform pengelolaan sampah\n");
    printf("  laut berbasis komunitas yang bertujuan menjaga\n");
    printf("  kelestarian lingkungan pesisir dan lautan.\n");

    yellow();
    printf("\n  Developer Marineranger\n");
    printf("  ──────────────────────────\n");
    reset();

    printf("\n  1.  Arief Rachman Hakim\n");
    printf("  2.  Muhammad Yusuf Razacky\n");
    printf("  3.  Nazwa Try Syakila\n");
    printf("  4.  Annisa Romadhoni\n");

    magenta();
    printf("  \n Misi    : Laut Bersih, Bumi Sehat!\n");
    reset();

    printf("\n  ─────────────────────────────────────────────\n");
}

// database

void createDatabase() {
    FILE *fp;

    const char *files[] = {
        "database.login",
        "database.register",
        "database.history",
        "database.relawan",
        "database.sampah",
        "database.reward",
        "database.kategori",
        "database.laporan"
    };

    for (int i = 0; i < 8; i++) {
        fp = fopen(files[i], "a");
        if (fp) fclose(fp);
    }

    // Init kategori sampah jika kosong
    fp = fopen("database.kategori", "r");
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    fclose(fp);

    if (size == 0) {
        fp = fopen("database.kategori", "w");
        fprintf(fp, "1|Organik|20\n");
        fprintf(fp, "2|Anorganik|50\n");
        fprintf(fp, "3|B3|80\n");
        fprintf(fp, "4|Residu|10\n");
        fprintf(fp, "5|Plastik Laut|70\n");
        fclose(fp);
    }

    // Init item reward jika kosong
    fp = fopen("database.reward", "r");
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fclose(fp);

    if (size == 0) {
        fp = fopen("database.reward", "w");
        fprintf(fp, "Tumbler|500|0\n");
        fprintf(fp, "Totebag|300|0\n");
        fprintf(fp, "Sticker Eco|100|0\n");
        fprintf(fp, "Topi Marine|700|0\n");
        fclose(fp);
    }
}

void catatLogin(char username[], char password[]) {
    FILE *fp;
    char datetime[100];
    getDateTime(datetime);

    fp = fopen("database.login", "a");
    if (fp == NULL) return;
    fprintf(fp, "%s|%s|%s\n", username, password, datetime);
    fclose(fp);
}

void autoSaveHistory(char username[], char aktivitas[]) {
    FILE *fp;
    char datetime[100];
    getDateTime(datetime);

    fp = fopen("database.history", "a");
    if (fp == NULL) return;
    fprintf(fp, "%s|%s|%s\n", username, aktivitas, datetime);
    fclose(fp);
}

// backupdatabase

void backupAllDatabase() {
    FILE *src, *dest;
    char ch, backupname[80];
    const char *files[] = {
        "database.login", "database.register", "database.history",
        "database.relawan", "database.sampah", "database.reward",
        "database.kategori", "database.laporan"
    };
    int totalFiles = 8;

    time_t t;
    time(&t);
    char timestamp[20];
    strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", localtime(&t));

    printf("\n  Membackup database...\n");

    for (int i = 0; i < totalFiles; i++) {
        src = fopen(files[i], "r");
        if (src == NULL) continue;

        sprintf(backupname, "backup_%s_%s.bak", files[i], timestamp);
        dest = fopen(backupname, "w");

        while ((ch = fgetc(src)) != EOF) fputc(ch, dest);

        fclose(src);
        fclose(dest);
        printf("  [OK] Backup %s\n", files[i]);
    }

    green();
    printf("\n  Backup semua database kamu selesai!\n");
    reset();

    autoSaveHistory("SYSTEM", "Backup semua database");
}

// register

void registerUser() {
    FILE *fp;
    struct User user;
    char datetime[100];
    char tempUser[50], tempPass[50], tempDate[100];

    clearScreen();
    logo();

    printf("\n  Daftar/Register\n");
    printf("  ───────────────────────────────\n");
    printf("  Username : ");
    scanf("%s", user.username);
    printf("  Password : ");
    scanf("%s", user.password);

    // Cek username sudah ada
    FILE *check = fopen("database.register", "r");
    int found = 0;
    if (check) {
        while (fscanf(check, "%49[^|]|%49[^|]|%99[^\n]\n", tempUser, tempPass, tempDate) != EOF) {
            if (strcmp(tempUser, user.username) == 0) { found = 1; break; }
        }
        fclose(check);
    }

    if (found) {
        red();
        printf("\n  Username sudah terdaftar!\n");
        reset();
        return;
    }

    getDateTime(datetime);
    strcpy(user.tanggalRegister, datetime);

    // Simpan ke database.register
    fp = fopen("database.register", "a");
    if (fp == NULL) {
        red();
        printf("\n  Gagal membuka file register!\n");
        reset();
        return;
    }
    fprintf(fp, "%s|%s|%s\n", user.username, user.password, user.tanggalRegister);
    fclose(fp);

    green();
    printf("\n  Pendaftaran berhasil! Selamat bergabung.\n");
    reset();

    autoSaveHistory(user.username, "User register");
}

int loginUser(char currentUser[], char currentPass[]) {
    FILE *fp;
    struct User user;
    char username[50], password[50], datetime[100];
    int found = 0;

    clearScreen();
    logo();

    printf("\n  Login/masuk\n");
    printf("  ────────────────────────────\n");
    printf("  Username : ");
    scanf("%s", username);
    printf("  Password : ");
    scanf("%s", password);

    fp = fopen("database.register", "r");
    if (fp == NULL) {
        red();
        printf("\n  File register tidak ditemukan!\n");
        reset();
        return 0;
    }

    while (fscanf(fp, "%49[^|]|%49[^|]|%99[^\n]\n",
                  user.username, user.password, datetime) != EOF) {
        if (strcmp(username, user.username) == 0 &&
            strcmp(password, user.password) == 0) {
            found = 1;
            strcpy(currentUser, username);
            strcpy(currentPass, password);
            break;
        }
    }
    fclose(fp);

    if (found) {
        // Catat login ke database.login
        catatLogin(currentUser, currentPass);

        green();
        printf("\n  Selamat datang, %s!\n", currentUser);
        reset();
        autoSaveHistory(currentUser, "User login");
        loading();
        return 1;
    }

    red();
    printf("\n  Yah kamu gagal login ><.\n");
    reset();
    return 0;
}

// ============== RANGER MANAGEMENT ==============

void tambahRanger(char currentUser[]) {
    FILE *fp;
    struct Ranger ranger;
    char datetime[100];

    fp = fopen("database.relawan", "a");
    if (fp == NULL) {
        red();
        printf("\n  Gagal membuka file relawan!\n");
        reset();
        return;
    }

    clearScreen();
    logo();

    printf("\n  Daftar Relawan Peduli Laut\n");
    printf("  ─────────────────────────────────\n");
    printf("  ID Ranger   : ");
    scanf("%d", &ranger.id);
    printf("  Nama Ranger : ");
    scanf(" %[^\n]", ranger.nama);
    printf("  Wilayah     : ");
    scanf(" %[^\n]", ranger.wilayah);

    getDateTime(datetime);
    strcpy(ranger.tanggalDaftar, datetime);
    strcpy(ranger.username, currentUser);

    fprintf(fp, "%d|%s|%s|%s|%s\n",
            ranger.id, ranger.username, ranger.nama,
            ranger.wilayah, ranger.tanggalDaftar);
    fclose(fp);

    green();
    printf("\n  Yeayy keren Kamu berhasil daftar menjadi relawan!\n");
    reset();

    autoSaveHistory(currentUser, "Daftar menjadi Ranger");
}

void lihatRanger() {
    FILE *fp;
    struct Ranger ranger;
    char datetime[100];

    clearScreen();
    logo();

    cyan();
    printf("\n  Data relawan\n");
    printf("  ─────────────────────────────────────────────\n");
    reset();

    fp = fopen("database.relawan", "r");
    if (fp == NULL) { printf("\n  Tidak ada data ranger.\n"); return; }

    int count = 0;
    while (fscanf(fp, "%d|%49[^|]|%99[^|]|%99[^|]|%99[^\n]\n",
                  &ranger.id, ranger.username, ranger.nama,
                  ranger.wilayah, datetime) != EOF) {
        count++;
        printf("\n  [%d]\n", count);
        printf("  ID       : %d\n", ranger.id);
        printf("  Username : %s\n", ranger.username);
        printf("  Nama     : %s\n", ranger.nama);
        printf("  Wilayah  : %s\n", ranger.wilayah);
        printf("  Daftar   : %s\n", datetime);
        printf("  ─────────────────────────────────────\n");
    }

    if (count == 0) printf("  Belum ada relawan ranger terdaftar.\n");

    fclose(fp);
}

void menuRanger(char currentUser[]) {
    int pilih;
    do {
        clearScreen();
        logo();

        printf("\n  Program Aksi peduli laut dari sampah\n");
        printf("  ─────────────────────────────────\n");
        printf("  1. Daftar Menjadi Ranger\n");
        printf("  2. Lihat Data Ranger\n");
        printf("  3. Kembali\n");
        printf("\n  Pilih : ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: tambahRanger(currentUser); pauseScreen(); break;
            case 2: lihatRanger(); pauseScreen(); break;
        }
    } while (pilih != 3);
}

void tampilKategoriSampah() {
    FILE *fp;
    int id, poinPerKg;
    char nama[50];

    fp = fopen("database.kategori", "r");
    if (fp == NULL) return;

    printf("\n  Kategori Sampah:\n");
    while (fscanf(fp, "%d|%49[^|]|%d\n", &id, nama, &poinPerKg) != EOF) {
        printf("  %d. %-15s (%d poin/kg)\n", id, nama, poinPerKg);
    }
    fclose(fp);
}

int hitungPoinBerdasarKategori(int kategori, float berat) {
    FILE *fp;
    int id, poinPerKg;
    char nama[50];

    fp = fopen("database.kategori", "r");
    if (fp == NULL) return berat * 5;

    while (fscanf(fp, "%d|%49[^|]|%d\n", &id, nama, &poinPerKg) != EOF) {
        if (id == kategori) { fclose(fp); return berat * poinPerKg; }
    }

    fclose(fp);
    return berat * 5;
}

char *getNamaKategori(int kategori) {
    static char nama[50];
    FILE *fp;
    int id, poinPerKg;

    fp = fopen("database.kategori", "r");
    if (fp == NULL) { strcpy(nama, "Unknown"); return nama; }

    while (fscanf(fp, "%d|%49[^|]|%d\n", &id, nama, &poinPerKg) != EOF) {
        if (id == kategori) { fclose(fp); return nama; }
    }

    strcpy(nama, "Unknown");
    fclose(fp);
    return nama;
}

void tampilRekomendasiBerdasarKategori(int kategori) {
    yellow();
    printf("\n  Ai rekomendasi pengolahan sampah\n");
    printf("  ────────────---───────────────────\n");
    reset();

    switch (kategori) {
        case 1:
            printf("  Kategori : ORGANIK\n");
            printf("  - Pupuk kompos alami\n");
            printf("  - Eco enzyme (cairan pembersih organik)\n");
            printf("  - Biogas untuk energi alternatif\n");
            printf("  - Bokashi untuk pengayaan tanah\n");
            break;
        case 2:
            printf("  Kategori : ANORGANIK\n");
            printf("  - Ecobrick untuk konstruksi ramah lingkungan\n");
            printf("  - Tas/dompet daur ulang plastik\n");
            printf("  - Pot tanaman dari botol bekas\n");
            printf("  - Komponen furniture daur ulang\n");
            break;
        case 3:
            printf("  Kategori : BAHAN BERBAHAYA (B3)\n");
            printf("  - Simpan di wadah berlabel khusus\n");
            printf("  - JANGAN dibakar atau dicampur limbah lain\n");
            printf("  - Serahkan ke pengelola B3 resmi\n");
            printf("  - Tunggu penanganan oleh pihak berwenang\n");
            break;
        case 4:
            printf("  Kategori : RESIDU\n");
            printf("  - Kurangi pembelian produk sekali pakai\n");
            printf("  - Gunakan produk reusable\n");
            printf("  - Buang ke tempat penampungan residu terpisah\n");
            break;
        case 5:
            printf("  Kategori : PLASTIK LAUT\n");
            printf("  - Ecobrick untuk proyek pembangunan laut\n");
            printf("  - Paving block plastik berkualitas tinggi\n");
            printf("  - Furniture outdoor daur ulang plastik laut\n");
            break;
        default:
            printf("  Kategori tidak dikenali.\n");
    }
}

int getNextSampahID() {
    FILE *fp;
    int maxID = 0, id;
    char line[200];

    fp = fopen("database.sampah", "r");
    if (fp == NULL) return 1;

    while (fgets(line, sizeof(line), fp) != NULL) {
        sscanf(line, "%d|", &id);
        if (id > maxID) maxID = id;
    }

    fclose(fp);
    return maxID + 1;
}

void inputSampah(char currentUser[]) {
    FILE *fp;
    struct Sampah sampah;
    char datetime[100], ulang;

    do {
        clearScreen();
        logo();

        printf("\n  Input Sampah Laut\n");
        printf("  ─────────────────────────────────\n");

        tampilKategoriSampah();

        sampah.id = getNextSampahID();
        strcpy(sampah.username, currentUser);

        printf("\n  ID Sampah (otomatis) : %d\n", sampah.id);
        printf("  Nama Sampah          : ");
        scanf(" %[^\n]", sampah.nama);
        printf("  Pilih Kategori       : ");
        scanf("%d", &sampah.kategori);

        if (sampah.kategori < 1 || sampah.kategori > 5) {
            red();
            printf("\n  Kategori tidak valid!\n");
            reset();
            pauseScreen();
            continue;
        }

        printf("  Berat (kg)           : ");
        scanf("%f", &sampah.berat);

        getDateTime(datetime);
        strcpy(sampah.tanggalInput, datetime);

        sampah.poin = hitungPoinBerdasarKategori(sampah.kategori, sampah.berat);

        fp = fopen("database.sampah", "a");
        if (fp == NULL) {
            red();
            printf("\n  Gagal menyimpan data!\n");
            reset();
            break;
        }

        fprintf(fp, "%d|%s|%s|%d|%.2f|%d|%s\n",
                sampah.id, sampah.username, sampah.nama,
                sampah.kategori, sampah.berat, sampah.poin,
                sampah.tanggalInput);
        fclose(fp);

        green();
        printf("\n  ─────────────────────────────────\n");
        printf("  Data sampah berhasil disimpan!\n");
        printf("  ───────────────────────────────────\n");
        reset();

        printf("  Nama Sampah  : %s\n", sampah.nama);
        printf("  Kategori     : %s\n", getNamaKategori(sampah.kategori));
        printf("  Berat        : %.2f kg\n", sampah.berat);
        printf("  Poin Didapat : %d\n", sampah.poin);
        printf("  Waktu        : %s\n", sampah.tanggalInput);

        tampilRekomendasiBerdasarKategori(sampah.kategori);

        autoSaveHistory(currentUser, "Input sampah laut");

        printf("\n  Input lagi? (y/n) : ");
        scanf(" %c", &ulang);

    } while (ulang == 'y' || ulang == 'Y');
}

int getNextLaporanID() {
    FILE *fp;
    int maxID = 0, id;
    char line[300];

    fp = fopen("database.laporan", "r");
    if (fp == NULL) return 1;

    while (fgets(line, sizeof(line), fp) != NULL) {
        sscanf(line, "%d|", &id);
        if (id > maxID) maxID = id;
    }

    fclose(fp);
    return maxID + 1;
}

void buatLaporanLingkungan(char currentUser[]) {
    FILE *fp;
    struct LaporanLingkungan laporan;
    char datetime[100];

    clearScreen();
    logo();

    printf("\n  Yuk buat Laporan Kamu\n");
    printf("  ─────────────────────────────────\n");
    printf("  Laporkan kondisi lingkungan laut di sekitar Anda!\n\n");

    laporan.id = getNextLaporanID();
    strcpy(laporan.username, currentUser);

    printf("  ID Laporan (otomatis) : %d\n", laporan.id);
    printf("  Lokasi Kejadian       : ");
    scanf(" %[^\n]", laporan.lokasiLaporan);

    printf("  Deskripsi Masalah     : ");
    scanf(" %[^\n]", laporan.deskripsiMasalah);

    printf("\n  Tingkat Keparahan:\n");
    printf("  1. Ringan  (Sedikit sampah, tidak berbahaya)\n");
    printf("  2. Sedang  (Pencemaran moderat, perlu perhatian)\n");
    printf("  3. Parah   (Darurat lingkungan, butuh tindakan segera)\n");
    printf("  Pilih     : ");
    scanf("%d", &laporan.tingkatKeparahan);

    if (laporan.tingkatKeparahan < 1 || laporan.tingkatKeparahan > 3) {
        red();
        printf("\n  Tingkat keparahan tidak valid!\n");
        reset();
        return;
    }

    strcpy(laporan.statusLaporan, "Terlapor");

    getDateTime(datetime);
    strcpy(laporan.tanggalLaporan, datetime);

    fp = fopen("database.laporan", "a");
    if (fp == NULL) {
        red();
        printf("\n  Gagal menyimpan laporan!\n");
        reset();
        return;
    }

    fprintf(fp, "%d|%s|%s|%s|%d|%s|%s\n",
            laporan.id, laporan.username,
            laporan.lokasiLaporan, laporan.deskripsiMasalah,
            laporan.tingkatKeparahan, laporan.statusLaporan,
            laporan.tanggalLaporan);
    fclose(fp);

    green();
    printf("\n  Laporan berhasil dikirim! Terima kasih peduli lingkungan.\n");
    reset();

    autoSaveHistory(currentUser, "Membuat laporan lingkungan");
}

void lihatLaporanSaya(char currentUser[]) {
    FILE *fp;
    struct LaporanLingkungan laporan;

    clearScreen();
    logo();

    cyan();
    printf("\n  History Laporan Saya\n");
    printf("  ─────────────────────────────────────────────\n");
    reset();

    fp = fopen("database.laporan", "r");
    if (fp == NULL) {
        printf("\n  Tidak ada data laporan.\n");
        return;
    }

    int count = 0;
    while (fscanf(fp, "%d|%49[^|]|%99[^|]|%199[^|]|%d|%29[^|]|%99[^\n]\n",
                  &laporan.id, laporan.username,
                  laporan.lokasiLaporan, laporan.deskripsiMasalah,
                  &laporan.tingkatKeparahan, laporan.statusLaporan,
                  laporan.tanggalLaporan) != EOF) {

        if (strcmp(laporan.username, currentUser) != 0) continue;
        count++;

        char *tingkat[] = {"", "Ringan", "Sedang", "Parah"};
        int t = laporan.tingkatKeparahan;
        if (t < 1 || t > 3) t = 1;

        printf("\n  Laporan #%d\n", laporan.id);
        printf("  Lokasi      : %s\n", laporan.lokasiLaporan);
        printf("  Masalah     : %s\n", laporan.deskripsiMasalah);
        printf("  Keparahan   : %s\n", tingkat[t]);
        printf("  Status      : %s\n", laporan.statusLaporan);
        printf("  Tanggal     : %s\n", laporan.tanggalLaporan);
        printf("  ─────────────────────────────────────\n");
    }

    if (count == 0) printf("  Anda belum memiliki laporan.\n");

    fclose(fp);
}

void lihatSemuaLaporan() {
    FILE *fp;
    struct LaporanLingkungan laporan;

    clearScreen();
    logo();

    cyan();
    printf("\n  History semua laporan\n");
    printf("  ────────────────────────────\n");
    reset();

    fp = fopen("database.laporan", "r");
    if (fp == NULL) {
        printf("\n  Tidak ada data laporan.\n");
        return;
    }

    int count = 0;
    while (fscanf(fp, "%d|%49[^|]|%99[^|]|%199[^|]|%d|%29[^|]|%99[^\n]\n",
                  &laporan.id, laporan.username,
                  laporan.lokasiLaporan, laporan.deskripsiMasalah,
                  &laporan.tingkatKeparahan, laporan.statusLaporan,
                  laporan.tanggalLaporan) != EOF) {
        count++;
        char *tingkat[] = {"", "Ringan", "Sedang", "Parah"};
        int t = laporan.tingkatKeparahan;
        if (t < 1 || t > 3) t = 1;

        printf("\n  [#%d] oleh: %s\n", laporan.id, laporan.username);
        printf("  Lokasi    : %s\n", laporan.lokasiLaporan);
        printf("  Masalah   : %s\n", laporan.deskripsiMasalah);
        printf("  Keparahan : %s\n", tingkat[t]);
        printf("  Status    : %s\n", laporan.statusLaporan);
        printf("  Tanggal   : %s\n", laporan.tanggalLaporan);
        printf("  ─────────────────────────────────────\n");
    }

    if (count == 0) printf("  Belum ada laporan masuk.\n");

    fclose(fp);
}

void updateStatusLaporan() {
    FILE *fp, *temp;
    struct LaporanLingkungan laporan;
    int targetID, updated = 0;
    char newStatus[30];

    clearScreen();
    logo();

    printf("\n  Update status laporan kamu\n");
    printf("  ─────────────────────────────────\n");

    lihatSemuaLaporan();

    printf("\n  Masukkan ID Laporan : ");
    scanf("%d", &targetID);

    printf("  Status Baru (Terlapor/Ditangani/Selesai) : ");
    scanf("%s", newStatus);

    fp = fopen("database.laporan", "r");
    temp = fopen("database.laporan.tmp", "w");
    if (!fp || !temp) {
        red();
        printf("\n  Gagal membuka file!\n");
        reset();
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%99[^|]|%199[^|]|%d|%29[^|]|%99[^\n]\n",
                  &laporan.id, laporan.username,
                  laporan.lokasiLaporan, laporan.deskripsiMasalah,
                  &laporan.tingkatKeparahan, laporan.statusLaporan,
                  laporan.tanggalLaporan) != EOF) {

        if (laporan.id == targetID) {
            strcpy(laporan.statusLaporan, newStatus);
            updated = 1;
        }

        fprintf(temp, "%d|%s|%s|%s|%d|%s|%s\n",
                laporan.id, laporan.username,
                laporan.lokasiLaporan, laporan.deskripsiMasalah,
                laporan.tingkatKeparahan, laporan.statusLaporan,
                laporan.tanggalLaporan);
    }

    fclose(fp);
    fclose(temp);

    remove("database.laporan");
    rename("database.laporan.tmp", "database.laporan");

    if (updated) {
        green();
        printf("\n  Status laporan #%d berhasil diupdate ke: %s\n", targetID, newStatus);
        reset();
        autoSaveHistory("ADMIN", "Update status laporan");
    } else {
        red();
        printf("\n  ID laporan tidak ditemukan.\n");
        reset();
    }
}

void menuLaporan(char currentUser[]) {
    int pilih;
    do {
        clearScreen();
        logo();

        printf("\n  Laporan Lingkungan\n");
        printf("  ─────────────────────────────────\n");
        printf("  1. Buat Laporan Baru\n");
        printf("  2. history Laporan Saya\n");
        printf("  3. history Semua Laporan\n");
        printf("  4. Update Status Laporan\n");
        printf("  5. Kembali\n");
        printf("\n  Pilih : ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: buatLaporanLingkungan(currentUser); pauseScreen(); break;
            case 2: lihatLaporanSaya(currentUser); pauseScreen(); break;
            case 3: lihatSemuaLaporan(); pauseScreen(); break;
            case 4: updateStatusLaporan(); pauseScreen(); break;
        }
    } while (pilih != 5);
}

// statistik 

void grafikBar(int jumlah) {
    for (int i = 0; i < jumlah && i < 40; i++) printf("|");
    printf("\n");
}

void laporanStatistik(char currentUser[]) {
    FILE *fp;
    struct Sampah sampah;
    char datetime[100];

    float totalBerat[6] = {0};
    int totalPoin[6] = {0};
    int count[6] = {0};
    int userTotalPoin = 0;

    fp = fopen("database.sampah", "r");
    if (fp == NULL) { printf("\n  Tidak ada data sampah.\n"); return; }

    while (fscanf(fp, "%d|%49[^|]|%99[^|]|%d|%f|%d|%99[^\n]\n",
                  &sampah.id, sampah.username, sampah.nama,
                  &sampah.kategori, &sampah.berat, &sampah.poin,
                  datetime) != EOF) {

        if (strcmp(sampah.username, currentUser) == 0) userTotalPoin += sampah.poin;

        if (sampah.kategori >= 1 && sampah.kategori <= 5) {
            totalBerat[sampah.kategori] += sampah.berat;
            totalPoin[sampah.kategori] += sampah.poin;
            count[sampah.kategori]++;
        }
    }
    fclose(fp);

    clearScreen();
    logo();

    blue();
    printf("\n  Statistik laporan\n");
    printf("  ──────────────────────────────────\n");
    reset();

    printf("\n  User  : %s\n", currentUser);
    printf("  Poin  : %d\n", userTotalPoin);

    float grandTotalBerat = 0;
    int grandTotalPoin = 0;
    for (int i = 1; i <= 5; i++) {
        grandTotalBerat += totalBerat[i];
        grandTotalPoin  += totalPoin[i];
    }

    printf("\n  Total Berat Global : %.2f kg\n", grandTotalBerat);
    printf("  Total Poin Global  : %d\n", grandTotalPoin);

    printf("\n  Grafik Sampah Per Kategori\n");
    printf("  ─────────────────────────────────────────────\n\n");

    char *kategori[] = {"", "Organik", "Anorganik", "B3", "Residu", "Plastik Laut"};
    for (int i = 1; i <= 5; i++) {
        printf("  %-13s (%2d item, %6.2f kg) : ", kategori[i], count[i], totalBerat[i]);
        grafikBar(count[i]);
        printf("  Poin: %d\n\n", totalPoin[i]);
    }
}

void tampilRewardItems() {
    FILE *fp;
    char nama[100], datetime[100];
    int poin, status;

    fp = fopen("database.reward", "r");
    if (fp == NULL) return;

    printf("\n  Item Reward Tersedia:\n");
    printf("  %-25s  %s\n", "Nama", "Poin");
    printf("  ─────────────────────────────────\n");

    while (fscanf(fp, "%99[^|]|%d|%d\n", nama, &poin, &status) != EOF) {
        printf("  %-25s  %d\n", nama, poin);
    }
    fclose(fp);
}

void tukarReward(char currentUser[]) {
    FILE *fp;
    int totalPoin = 0, poinDigunakan = 0;
    int id, poin;
    char user[50], nama[100], datetime[100];
    char namaReward[100];
    float berat;

    // Hitung total poin user
    fp = fopen("database.sampah", "r");
    if (fp) {
        while (fscanf(fp, "%d|%49[^|]|%99[^|]|%d|%f|%d|%99[^\n]\n",
                      &id, user, nama, &id, &berat, &poin, datetime) != EOF) {
            if (strcmp(user, currentUser) == 0) totalPoin += poin;
        }
        fclose(fp);
    }

    clearScreen();
    logo();

    printf("\n  Yuk tuker reward\n");
    printf("  ─────────────────────────────────\n");
    printf("  Total Poin Anda: %d\n", totalPoin);

    tampilRewardItems();

    printf("\n  Nama Reward yang ingin ditukar : ");
    scanf(" %[^\n]", namaReward);

    // Cari reward
    int rewardPoin = -1, rewardStatus;
    char tempNama[100];
    int tempPoin, tempStatus;

    fp = fopen("database.reward", "r");
    if (fp) {
        while (fscanf(fp, "%99[^|]|%d|%d\n", tempNama, &tempPoin, &tempStatus) != EOF) {
            if (strcmp(tempNama, namaReward) == 0) {
                rewardPoin = tempPoin;
                rewardStatus = tempStatus;
                break;
            }
        }
        fclose(fp);
    }

    if (rewardPoin == -1) {
        red();
        printf("\n  Reward tidak ditemukan!\n");
        reset();
        return;
    }

    if (totalPoin < rewardPoin) {
        red();
        printf("\n  Poin tidak cukup! Butuh %d, milik Anda %d.\n", rewardPoin, totalPoin);
        reset();
        return;
    }

    getDateTime(datetime);

    fp = fopen("database.reward", "a");
    if (fp) {
        fprintf(fp, "%s|%d|1|%s|%s\n", namaReward, rewardPoin, currentUser, datetime);
        fclose(fp);
    }

    green();
    printf("\n  Selamat! Reward '%s' berhasil ditukar!\n", namaReward);
    reset();

    autoSaveHistory(currentUser, "Tukar reward");
}

void menuUtama(char currentUser[]) {
    int pilih;

    do {
        clearScreen();
        logo();

        cyan();
        printf("\n  Hai, %s!\n", currentUser);
        reset();

        printf("\n  Beranda Utama\n");
        printf("  ─────────────────────────────\n");
        printf("  1. Input Data Sampah\n");
        printf("  2. Laporan Statistik\n");
        printf("  3. Laporan Lingkungan\n");
        printf("  4. Program Ranger\n");
        printf("  5. Reward Spesial\n");
        printf("  6. Backup Database\n");
        printf("  7. Tentang Kami\n");
        printf("  8. Keluar\n");
        printf("  ─────────────────────────────\n");
        printf("  Pilih : ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1: inputSampah(currentUser); break;
            case 2: laporanStatistik(currentUser); pauseScreen(); break;
            case 3: menuLaporan(currentUser); break;
            case 4: menuRanger(currentUser); break;
            case 5: tukarReward(currentUser); pauseScreen(); break;
            case 6:
                clearScreen(); logo();
                backupAllDatabase();
                pauseScreen();
                break;
            case 7: tentangKami(); pauseScreen(); break;
            case 8:
                green();
                printf("\n  Sampai jumpa! Jaga laut kita bersama.\n\n");
                reset();
                autoSaveHistory(currentUser, "User logout");
                break;
            default:
                red();
                printf("\n  Pilihan tidak valid!\n");
                reset();
                pauseScreen();
        }
    } while (pilih != 8);
}

// ============== MAIN ==============

int main() {
    createDatabase();

    int pilih;
    char currentUser[50] = "";
    char currentPass[50] = "";

    do {
        clearScreen();
        logo();

        printf("\n  Selamat Datang di MarineRanger\n");
        printf("  Bersama kita jaga kebersihan laut!\n");

        printf("\n  1. Login\n");
        printf("  2. Daftar Akun\n");
        printf("  3. Tentang Kami\n");
        printf("  4. Keluar\n");
        printf("  ─────────────────────────────────\n");
        printf("  Pilih : ");
        scanf("%d", &pilih);

        switch (pilih) {
            case 1:
                if (loginUser(currentUser, currentPass)) {
                    menuUtama(currentUser);
                } else {
                    pauseScreen();
                }
                break;

            case 2:
                registerUser();
                pauseScreen();
                break;

            case 3:
                tentangKami();
                pauseScreen();
                break;

            case 4:
                green();
                printf("\n  Terima kasih telah peduli lingkungan!\n\n");
                reset();
                break;

            default:
                red();
                printf("\n  Pilihan tidak valid!\n");
                reset();
                pauseScreen();
        }
    } while (pilih != 4);

    return 0;
}
    