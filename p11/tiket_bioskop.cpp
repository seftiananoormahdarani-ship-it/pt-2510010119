#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_BLOK = 10;

// Tingkat 1: tiga sub-masalah yang dipanggil main
void tampilkanDenah(const string blok[], const int harga[], const int kapasitas[], const int terisi[], int jumlah);
void layaniPemesanan(const string blok[], const int harga[], int kapasitas[], int terisi[], int terjual[], int jumlah);
void cetakPendapatan(const string blok[], const int harga[], const int terjual[], int jumlah);

// Tingkat 2: pembantu yang dipakai oleh tingkat 1 (bacaBulat juga dipakai main)
int bacaBulat(string label, int bawah, int atas);
int cetakTiket(const string blok[], const int harga[], const int pesan[], int jumlah);
int indeksTerlaris(const int terjual[], int jumlah);

int main() {
    string blok[MAKS_BLOK] = {"Reguler A", "Reguler B", "VIP Gold", "VIP Silver", "Sweetbox"};
    int harga[MAKS_BLOK] = {15000, 12000, 5000, 6000, 8000};
    int kapasitas[MAKS_BLOK] = {10, 8, 20, 15, 12};
    int terisi[MAKS_BLOK] = {};
    int terjual[MAKS_BLOK] = {};
    int jumlah_blok = 5;

    int pilihan = 0;
    do {
        cout << "\n=== Kasir Tiket Bioskop ===\n";
        cout << "1. Lihat denah kursi\n";
        cout << "2. Pesan tiket\n";
        cout << "3. Rekap pendapatan\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 3);

        switch (pilihan) {
            case 1:
                tampilkanDenah(blok, harga, kapasitas, terisi, jumlah_blok);
                break;
            case 2:
                layaniPemesanan(blok, harga, kapasitas, terisi, terjual, jumlah_blok);
                break;
            case 3:
                cetakPendapatan(blok, harga, terjual, jumlah_blok);
                break;
            default:
                cout << "Loket bioskop ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);

    return 0;
}

// Mencetak daftar blok kursi bernomor beserta harga dan sisa kursi kosong.
void tampilkanDenah(const string blok[], const int harga[], const int kapasitas[], const int terisi[], int jumlah) {
    cout << "\nNo  Blok Kursi       Harga  Sisa\n";
    for (int i = 0; i < jumlah; i++) {
        int sisa = kapasitas[i] - terisi[i];
        cout << setw(2) << i + 1 << "  "
             << left << setw(16) << blok[i]
             << right << setw(7) << harga[i]
             << setw(6) << sisa << "\n";
    }
}

// Satu pelanggan: pilih blok berulang sampai 0, catat pesanan, cetak tiket, lalu perbarui kursi & terjual.
void layaniPemesanan(const string blok[], const int harga[], int kapasitas[], int terisi[], int terjual[], int jumlah) {
    int pesan[MAKS_BLOK] = {};
    tampilkanDenah(blok, harga, kapasitas, terisi, jumlah);

    int nomor = bacaBulat("Nomor blok (0 selesai)", 0, jumlah);
    while (nomor != 0) {
        int i = nomor - 1;
        int sisa = kapasitas[i] - terisi[i] - pesan[i];
        if (sisa <= 0) {
            cout << "Kursi " << blok[i] << " penuh/habis.\n";
        } else {
            cout << "Sisa kursi " << blok[i] << ": " << sisa << "\n";
            int banyak = bacaBulat("Banyak kursi", 1, sisa);
            pesan[i] += banyak;
        }
        nomor = bacaBulat("Nomor blok (0 selesai)", 0, jumlah);
    }

    int total = cetakTiket(blok, harga, pesan, jumlah);
    if (total > 0) {
        for (int i = 0; i < jumlah; i++) {
            terisi[i] += pesan[i];
            terjual[i] += pesan[i];
        }
    }
}

// Mencetak rekap seluruh pendapatan dan blok kursi terlaris.
void cetakPendapatan(const string blok[], const int harga[], const int terjual[], int jumlah) {
    int total = 0;
    int kursi_laku = 0;
    cout << "\n--- Rekap Pendapatan ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (terjual[i] > 0) {
            cout << left << setw(16) << blok[i] << right << setw(4) << terjual[i]
                 << " x " << setw(6) << harga[i] << " = " << setw(7) << terjual[i] * harga[i] << "\n";
            total += terjual[i] * harga[i];
            kursi_laku += terjual[i];
        }
    }
    cout << "Total pendapatan : " << total << "\n";
    if (kursi_laku > 0) {
        int t = indeksTerlaris(terjual, jumlah);
        cout << "Terlaris         : " << blok[t] << " (" << terjual[t] << " kursi)\n";
    } else {
        cout << "Belum ada penjualan tiket.\n";
    }
}

// Pembacaan aman bilangan bulat dalam rentang bawah..atas.
int bacaBulat(string label, int bawah, int atas) {
    int n = 0;
    cout << label << ": ";
    cin >> n;
    while (cin.fail() || n < bawah || n > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". " << label << ": ";
        cin >> n;
    }
    return n;
}

// Mencetak rincian tiket yang dipesan dan mengembalikan total biayanya.
int cetakTiket(const string blok[], const int harga[], const int pesan[], int jumlah) {
    int total = 0;
    cout << "\n--- Tiket ---\n";
    for (int i = 0; i < jumlah; i++) {
        if (pesan[i] > 0) {
            cout << left << setw(16) << blok[i] << right << setw(3) << pesan[i]
                 << " x " << setw(6) << harga[i] << " = " << setw(7) << pesan[i] * harga[i] << "\n";
            total += pesan[i] * harga[i];
        }
    }
    if (total == 0) {
        cout << "Tidak ada pemesanan tiket.\n";
    } else {
        cout << "Total            : " << total << "\n";
    }
    return total;
}

// Mengembalikan indeks blok dengan jumlah kursi terjual terbanyak.
int indeksTerlaris(const int terjual[], int jumlah) {
    int terlaris = 0;
    for (int i = 1; i < jumlah; i++) {
        if (terjual[i] > terjual[terlaris]) {
            terlaris = i;
        }
    }
    return terlaris;
}