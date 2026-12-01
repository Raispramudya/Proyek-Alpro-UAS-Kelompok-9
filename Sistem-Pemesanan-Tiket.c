#include <stdio.h>

#define JUMLAH_TRANSPORTASI 3
#define JUMLAH_RUTE 3
#define MAKS_KELAS 3
#define MAKS_KURSI 300
#define MAKS_PESANAN 100
#define JUMLAH_BARIS_STATUS 27

/* Status pesanan menggunakan enum. */
enum StatusPesanan {
    PESANAN_AKTIF,
    PESANAN_DIBATALKAN
};

/* Struct untuk menyimpan data setiap pesanan. */
typedef struct {
    int transportasi;
    int rute;
    int kelas;
    int jumlahTiket;
    int nomorKursi[MAKS_KURSI];
    enum StatusPesanan status;
} Pesanan;

/* Data harga untuk setiap transportasi dan rute. */
const int harga[JUMLAH_TRANSPORTASI][JUMLAH_RUTE] = {
    {150000, 275000, 385000},
    {85000, 65000, 180000},
    {850000, 1150000, 1250000}
};

/* Kapasitas setiap kelas. */
const int kapasitas[JUMLAH_TRANSPORTASI][MAKS_KELAS] = {
    {50, 300, 0},
    {12, 50, 0},
    {15, 30, 120}
};

/* Jumlah kursi di sisi kiri dan kanan. */
const int kursiKiri[JUMLAH_TRANSPORTASI][MAKS_KELAS] = {
    {2, 2, 0},
    {1, 2, 0},
    {1, 2, 3}
};

const int kursiKanan[JUMLAH_TRANSPORTASI][MAKS_KELAS] = {
    {2, 2, 0},
    {1, 2, 0},
    {1, 2, 3}
};

/*
   Array dua dimensi untuk status kursi.
   Setiap baris mewakili kombinasi transportasi, kelas, dan rute.
   Nilai 0 berarti tersedia, sedangkan 1 berarti sudah dipesan.
*/
int statusKursi[JUMLAH_BARIS_STATUS][MAKS_KURSI] = {0};

/* Array untuk menyimpan seluruh pesanan. */
Pesanan daftarPesanan[MAKS_PESANAN];
int jumlahPesanan = 0;

/* Array sementara saat pengguna memilih kursi. */
int kursiSementara[MAKS_KURSI];
int tandaPilihan[MAKS_KURSI];

/* Prototype fungsi. */
void garis(void);
int bacaAngka(int minimum, int maksimum);
int jumlahKelas(int transportasi);
int barisStatus(int transportasi, int rute, int kelas);
int hitungKursiTersedia(int transportasi, int rute, int kelas);
int persenDiskon(int jumlah);
int hitungSubtotal(int transportasi, int rute, int jumlah);
int hitungPotongan(int transportasi, int rute, int jumlah);
int hitungTotal(int transportasi, int rute, int jumlah);
int pilihKursi(int transportasi, int rute, int kelas, int jumlah);
void tampilkanNamaTransportasi(int transportasi);
void tampilkanNamaTujuan(int transportasi, int rute);
void tampilkanNamaKelas(int transportasi, int kelas);
void tampilkanRute(int transportasi);
void tampilkanPilihanKelas(int transportasi);
void tampilkanSatuKursi(int nomor, int baris, int jumlahMaksimum);
void tampilkanDenahKursi(int transportasi, int rute, int kelas);
void tampilkanDaftarKursi(Pesanan pesanan);
void tampilkanRincian(Pesanan pesanan);
void tampilkanStruk(Pesanan pesanan, int nomor);
void buatPesanan(void);
void tampilkanDaftarPesanan(void);
void batalkanPesanan(void);

int main(void) {
    int pilihan = -1;

    garis();
    printf("       SISTEM PEMESANAN TIKET TRANSPORTASI\n");
    printf("             Rute keberangkatan Bandung\n");
    garis();

    while (pilihan != 0) {
        printf("\nMENU UTAMA\n");
        printf("1. Pesan tiket\n");
        printf("2. Lihat daftar pesanan\n");
        printf("3. Batalkan pesanan\n");
        printf("0. Keluar\n");

        pilihan = bacaAngka(0, 3);

        switch (pilihan) {
            case 1:
                buatPesanan();
                break;
            case 2:
                tampilkanDaftarPesanan();
                break;
            case 3:
                batalkanPesanan();
                break;
            case 0:
                printf("Terima kasih telah menggunakan program ini.\n");
                break;
        }
    }

    return 0;
}

void garis(void) {
    printf("------------------------------------------------------------\n");
}

/* Membaca angka dan memeriksa batas pilihan menggunakan do-while. */
int bacaAngka(int minimum, int maksimum) {
    int angka = minimum - 1;

    do {
        printf("Masukkan pilihan (%d-%d): ", minimum, maksimum);
        scanf("%d", &angka);

        if (angka < minimum || angka > maksimum) {
            printf("Pilihan tidak tersedia. Silakan coba lagi.\n");
        }
    } while (angka < minimum || angka > maksimum);

    return angka;
}

int jumlahKelas(int transportasi) {
    if (transportasi == 1) {
        return 2;
    } else if (transportasi == 2) {
        return 2;
    } else {
        return 3;
    }
}

/* Mengubah kombinasi transportasi, rute, dan kelas menjadi nomor baris array. */
int barisStatus(int transportasi, int rute, int kelas) {
    return (transportasi - 1) * 9 + (kelas - 1) * 3 + (rute - 1);
}

int hitungKursiTersedia(int transportasi, int rute, int kelas) {
    int tersedia = 0;
    int baris = barisStatus(transportasi, rute, kelas);

    for (int i = 0; i < kapasitas[transportasi - 1][kelas - 1]; i++) {
        if (statusKursi[baris][i] == 0) {
            tersedia++;
        }
    }

    return tersedia;
}

int persenDiskon(int jumlah) {
    if (jumlah >= 5) {
        return 10;
    } else if (jumlah >= 3) {
        return 5;
    } else {
        return 0;
    }
}

int hitungSubtotal(int transportasi, int rute, int jumlah) {
    return harga[transportasi - 1][rute - 1] * jumlah;
}

int hitungPotongan(int transportasi, int rute, int jumlah) {
    return hitungSubtotal(transportasi, rute, jumlah) * persenDiskon(jumlah) / 100;
}

int hitungTotal(int transportasi, int rute, int jumlah) {
    return hitungSubtotal(transportasi, rute, jumlah) -
           hitungPotongan(transportasi, rute, jumlah);
}

void tampilkanNamaTransportasi(int transportasi) {
    switch (transportasi) {
        case 1:
            printf("Kereta");
            break;
        case 2:
            printf("Bus");
            break;
        case 3:
            printf("Pesawat");
            break;
    }
}

void tampilkanNamaTujuan(int transportasi, int rute) {
    switch (transportasi) {
        case 1:
            switch (rute) {
                case 1:
                    printf("Jakarta");
                    break;
                case 2:
                    printf("Yogyakarta");
                    break;
                case 3:
                    printf("Surabaya");
                    break;
            }
            break;
        case 2:
            switch (rute) {
                case 1:
                    printf("Cirebon");
                    break;
                case 2:
                    printf("Tasikmalaya");
                    break;
                case 3:
                    printf("Yogyakarta");
                    break;
            }
            break;
        case 3:
            switch (rute) {
                case 1:
                    printf("Denpasar");
                    break;
                case 2:
                    printf("Medan");
                    break;
                case 3:
                    printf("Makassar");
                    break;
            }
            break;
    }
}

void tampilkanNamaKelas(int transportasi, int kelas) {
    switch (transportasi) {
        case 1:
            switch (kelas) {
                case 1:
                    printf("Premium");
                    break;
                case 2:
                    printf("Ekonomi");
                    break;
            }
            break;
        case 2:
            switch (kelas) {
                case 1:
                    printf("Sleeper");
                    break;
                case 2:
                    printf("Ekonomis");
                    break;
            }
            break;
        case 3:
            switch (kelas) {
                case 1:
                    printf("First Class");
                    break;
                case 2:
                    printf("Bisnis");
                    break;
                case 3:
                    printf("Ekonomi");
                    break;
            }
            break;
    }
}

void tampilkanRute(int transportasi) {
    printf("\nRUTE ");
    tampilkanNamaTransportasi(transportasi);
    printf(" DARI BANDUNG\n");

    for (int i = 1; i <= JUMLAH_RUTE; i++) {
        printf("%d. ", i);
        tampilkanNamaTujuan(transportasi, i);
        printf(" - Rp%d per tiket\n", harga[transportasi - 1][i - 1]);
    }
    printf("0. Kembali\n");
}

void tampilkanPilihanKelas(int transportasi) {
    printf("\nPILIH KELAS ");
    tampilkanNamaTransportasi(transportasi);
    printf("\n");

    for (int i = 1; i <= jumlahKelas(transportasi); i++) {
        printf("%d. ", i);
        tampilkanNamaKelas(transportasi, i);
        printf(" - Kapasitas %d tiket\n", kapasitas[transportasi - 1][i - 1]);
    }
    printf("0. Kembali\n");
}

void tampilkanSatuKursi(int nomor, int baris, int jumlahMaksimum) {
    if (nomor > jumlahMaksimum) {
        printf("       ");
    } else if (statusKursi[baris][nomor - 1] == 1) {
        printf("[XX]   ");
    } else if (tandaPilihan[nomor - 1] == 1) {
        printf("[**]   ");
    } else {
        printf("[%03d]  ", nomor);
    }
}

void tampilkanDenahKursi(int transportasi, int rute, int kelas) {
    int baris = barisStatus(transportasi, rute, kelas);
    int jumlahMaksimum = kapasitas[transportasi - 1][kelas - 1];

    printf("\nDENAH KURSI\n");
    printf("[Nomor] = tersedia, [XX] = sudah dipesan, [**] = pilihan Anda\n");
    printf("                 BAGIAN KIRI          LORONG          BAGIAN KANAN\n");

    /* First Class mempunyai enam kursi kiri, enam kursi kanan, dan tiga kursi tambahan. */
    if (transportasi == 3 && kelas == 1) {
        for (int i = 0; i < 6; i++) {
            printf("Baris %d         ", i + 1);
            tampilkanSatuKursi(i + 1, baris, jumlahMaksimum);
            printf("              ||       ");
            tampilkanSatuKursi(i + 7, baris, jumlahMaksimum);
            printf("\n");
        }

        printf("Baris 7         ");
        tampilkanSatuKursi(13, baris, jumlahMaksimum);
        tampilkanSatuKursi(14, baris, jumlahMaksimum);
        printf("       ||       ");
        tampilkanSatuKursi(15, baris, jumlahMaksimum);
        printf("\n");
    } else {
        int kiri = kursiKiri[transportasi - 1][kelas - 1];
        int kanan = kursiKanan[transportasi - 1][kelas - 1];
        int kursiPerBaris = kiri + kanan;
        int jumlahBaris = (jumlahMaksimum + kursiPerBaris - 1) / kursiPerBaris;

        for (int i = 0; i < jumlahBaris; i++) {
            printf("Baris %d         ", i + 1);

            for (int j = 0; j < kiri; j++) {
                int nomor = i * kursiPerBaris + j + 1;
                tampilkanSatuKursi(nomor, baris, jumlahMaksimum);
            }

            printf("       ||       ");

            for (int j = 0; j < kanan; j++) {
                int nomor = i * kursiPerBaris + kiri + j + 1;
                tampilkanSatuKursi(nomor, baris, jumlahMaksimum);
            }

            printf("\n");
        }
    }
}

int pilihKursi(int transportasi, int rute, int kelas, int jumlah) {
    int dipilih = 0;
    int jumlahMaksimum = kapasitas[transportasi - 1][kelas - 1];

    for (int i = 0; i < MAKS_KURSI; i++) {
        kursiSementara[i] = 0;
        tandaPilihan[i] = 0;
    }

    while (dipilih < jumlah) {
        int nomor;

        tampilkanDenahKursi(transportasi, rute, kelas);
        printf("\nPilih kursi ke-%d dari %d. Masukkan 0 untuk membatalkan.\n",
               dipilih + 1, jumlah);
        nomor = bacaAngka(0, jumlahMaksimum);

        if (nomor == 0) {
            printf("Pemilihan kursi dibatalkan.\n");
            return 0;
        }

        int baris = barisStatus(transportasi, rute, kelas);

        if (statusKursi[baris][nomor - 1] == 1) {
            printf("Kursi sudah dipesan. Silakan pilih kursi lain.\n");
        } else if (tandaPilihan[nomor - 1] == 1) {
            printf("Kursi sudah Anda pilih. Silakan pilih nomor lain.\n");
        } else {
            tandaPilihan[nomor - 1] = 1;
            kursiSementara[dipilih] = nomor;
            dipilih++;
        }
    }

    tampilkanDenahKursi(transportasi, rute, kelas);
    return 1;
}

void tampilkanDaftarKursi(Pesanan pesanan) {
    printf("Kursi           : ");

    for (int i = 0; i < pesanan.jumlahTiket; i++) {
        printf("%d", pesanan.nomorKursi[i]);

        if (i < pesanan.jumlahTiket - 1) {
            printf(", ");
        }
    }

    printf("\n");
}

void tampilkanRincian(Pesanan pesanan) {
    printf("Transportasi    : ");
    tampilkanNamaTransportasi(pesanan.transportasi);
    printf("\nKelas           : ");
    tampilkanNamaKelas(pesanan.transportasi, pesanan.kelas);
    printf("\nRute            : Bandung -> ");
    tampilkanNamaTujuan(pesanan.transportasi, pesanan.rute);
    printf("\nJumlah tiket    : %d\n", pesanan.jumlahTiket);
    tampilkanDaftarKursi(pesanan);
    printf("Harga per tiket : Rp%d\n", harga[pesanan.transportasi - 1][pesanan.rute - 1]);
    printf("Subtotal        : Rp%d\n",
           hitungSubtotal(pesanan.transportasi, pesanan.rute, pesanan.jumlahTiket));
    printf("Diskon          : %d%%\n", persenDiskon(pesanan.jumlahTiket));
    printf("Potongan        : Rp%d\n",
           hitungPotongan(pesanan.transportasi, pesanan.rute, pesanan.jumlahTiket));
    printf("Total bayar     : Rp%d\n",
           hitungTotal(pesanan.transportasi, pesanan.rute, pesanan.jumlahTiket));
}

void tampilkanStruk(Pesanan pesanan, int nomor) {
    printf("\n");
    garis();
    printf("STRUK PEMESANAN TKT-%03d\n", nomor);
    garis();
    tampilkanRincian(pesanan);
    printf("Status          : Dikonfirmasi\n");
    garis();
}

void buatPesanan(void) {
    int transportasi, rute, kelas, jumlah, konfirmasi;
    int tersedia;

    if (jumlahPesanan >= MAKS_PESANAN) {
        printf("Daftar pesanan sudah penuh.\n");
        return;
    }

    printf("\nPILIH TRANSPORTASI\n");
    printf("1. Kereta\n");
    printf("2. Bus\n");
    printf("3. Pesawat\n");
    printf("0. Kembali\n");
    transportasi = bacaAngka(0, JUMLAH_TRANSPORTASI);

    if (transportasi == 0) {
        return;
    }

    tampilkanRute(transportasi);
    rute = bacaAngka(0, JUMLAH_RUTE);

    if (rute == 0) {
        return;
    }

    tampilkanPilihanKelas(transportasi);
    kelas = bacaAngka(0, jumlahKelas(transportasi));

    if (kelas == 0) {
        return;
    }

    tersedia = hitungKursiTersedia(transportasi, rute, kelas);

    printf("\nKapasitas kelas: %d tiket\n",
           kapasitas[transportasi - 1][kelas - 1]);
    printf("Kursi tersedia : %d tiket\n", tersedia);

    if (tersedia == 0) {
        printf("Maaf, tiket untuk kelas ini sudah habis.\n");
        return;
    }

    printf("Diskon 5%% untuk 3-4 tiket.\n");
    printf("Diskon 10%% untuk 5 tiket atau lebih.\n");
    printf("Masukkan 0 untuk membatalkan.\n");
    jumlah = bacaAngka(0, tersedia);

    if (jumlah == 0) {
        printf("Pemesanan dibatalkan.\n");
        return;
    }

    if (pilihKursi(transportasi, rute, kelas, jumlah) == 0) {
        printf("Pemesanan dibatalkan.\n");
        return;
    }

    Pesanan pesanan;
    pesanan.transportasi = transportasi;
    pesanan.rute = rute;
    pesanan.kelas = kelas;
    pesanan.jumlahTiket = jumlah;
    pesanan.status = PESANAN_AKTIF;

    for (int i = 0; i < jumlah; i++) {
        pesanan.nomorKursi[i] = kursiSementara[i];
    }

    printf("\nRINGKASAN PEMESANAN\n");
    garis();
    tampilkanRincian(pesanan);
    garis();
    printf("1. Konfirmasi pesanan\n");
    printf("0. Batalkan pesanan\n");
    konfirmasi = bacaAngka(0, 1);

    if (konfirmasi == 0) {
        printf("Pemesanan dibatalkan. Kursi tetap tersedia.\n");
        return;
    }

    /* Kursi menjadi terisi setelah pesanan dikonfirmasi. */
    int baris = barisStatus(transportasi, rute, kelas);

    for (int i = 0; i < jumlah; i++) {
        statusKursi[baris][pesanan.nomorKursi[i] - 1] = 1;
    }

    daftarPesanan[jumlahPesanan] = pesanan;
    jumlahPesanan++;

    tampilkanStruk(daftarPesanan[jumlahPesanan - 1], jumlahPesanan);
}

void tampilkanDaftarPesanan(void) {
    if (jumlahPesanan == 0) {
        printf("\nBelum ada pesanan.\n");
        return;
    }

    printf("\nDAFTAR PESANAN\n");
    garis();

    for (int i = 0; i < jumlahPesanan; i++) {
        printf("Kode            : TKT-%03d\n", i + 1);
        printf("Transportasi    : ");
        tampilkanNamaTransportasi(daftarPesanan[i].transportasi);
        printf("\nKelas           : ");
        tampilkanNamaKelas(daftarPesanan[i].transportasi, daftarPesanan[i].kelas);
        printf("\nTujuan          : ");
        tampilkanNamaTujuan(daftarPesanan[i].transportasi, daftarPesanan[i].rute);
        printf("\nJumlah tiket    : %d\n", daftarPesanan[i].jumlahTiket);
        printf("Total bayar     : Rp%d\n",
               hitungTotal(daftarPesanan[i].transportasi,
                           daftarPesanan[i].rute,
                           daftarPesanan[i].jumlahTiket));

        if (daftarPesanan[i].status == PESANAN_AKTIF) {
            printf("Status          : Aktif\n");
        } else {
            printf("Status          : Dibatalkan\n");
        }

        garis();
    }
}

void batalkanPesanan(void) {
    int nomor, konfirmasi;
    int baris;

    tampilkanDaftarPesanan();

    if (jumlahPesanan == 0) {
        return;
    }

    printf("Masukkan nomor pesanan yang ingin dibatalkan.\n");
    printf("Masukkan 0 untuk kembali.\n");
    nomor = bacaAngka(0, jumlahPesanan);

    if (nomor == 0) {
        return;
    }

    if (daftarPesanan[nomor - 1].status == PESANAN_DIBATALKAN) {
        printf("Pesanan tersebut sudah dibatalkan.\n");
        return;
    }

    printf("Batalkan pesanan TKT-%03d?\n", nomor);
    konfirmasi = bacaAngka(0, 1);

    if (konfirmasi == 1) {
        baris = barisStatus(daftarPesanan[nomor - 1].transportasi,
                            daftarPesanan[nomor - 1].rute,
                            daftarPesanan[nomor - 1].kelas);

        for (int i = 0; i < daftarPesanan[nomor - 1].jumlahTiket; i++) {
            int kursi = daftarPesanan[nomor - 1].nomorKursi[i];
            statusKursi[baris][kursi - 1] = 0;
        }

        daftarPesanan[nomor - 1].status = PESANAN_DIBATALKAN;
        printf("Pesanan berhasil dibatalkan. Kursi tersedia kembali.\n");
    } else {
        printf("Pembatalan tidak dilakukan.\n");
    }
}
