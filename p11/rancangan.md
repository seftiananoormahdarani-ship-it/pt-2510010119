# Rancangan Top-Down: Kasir Tiket Bioskop

Rancangan ini ditulis sebelum kode program dibuat, mengikuti format perancangan top-down Pertemuan 11.

## 1. Masalah dan pengguna

Petugas loket bioskop melayani pelanggan satu per satu: pelanggan memilih blok kursi dan jumlahnya, kasir menghitung total dan mencetak tiket, sisa kursi berkurang, dan jumlah kursi terjual bertambah. Di akhir sesi petugas ingin melihat rekap pendapatan dan blok kursi terlaris. Pengguna: satu petugas loket, pada satu komputer, melalui terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu blok kursi)

| Larik                  | Tipe     | Isi                                              | Berubah selama program?          |
|------------------------|----------|--------------------------------------------------|----------------------------------|
| `blok[MAKS_BLOK]`      | `string` | nama blok kursi                                  | tidak                            |
| `harga[MAKS_BLOK]`     | `int`    | harga tiket per kursi (rupiah)                   | tidak                            |
| `kapasitas[MAKS_BLOK]` | `int`    | kapasitas awal kursi tiap blok                   | tidak                            |
| `terisi[MAKS_BLOK]`    | `int`    | jumlah kursi terisi sejak loket dibuka           | ya, bertambah saat tiket dipesan |
| `terjual[MAKS_BLOK]`   | `int`    | jumlah kursi terjual sejak loket dibuka          | ya, bertambah saat tiket dipesan |
| `jumlah_blok`          | `int`    | banyaknya blok terpakai (5 dari daya tampung 10) | tidak                            |

## 3. Bagan hierarki

main
|- bacaBulat            (tingkat 2, dipakai juga oleh layaniPemesanan)
|- tampilkanDenah       (tingkat 1, dipakai juga oleh layaniPemesanan)
|- layaniPemesanan      (tingkat 1)
|    |- tampilkanDenah
|    |- bacaBulat
|    |- cetakTiket      (tingkat 2)
|- cetakPendapatan      (tingkat 1)
|- indeksTerlaris  (tingkat 2)

## 4. Tabel fungsi

| Fungsi                                                             | Tugas (satu kalimat)                                                         | Parameter                                      | Mengembalikan  | Tahap |
|--------------------------------------------------------------------|------------------------------------------------------------------------------|------------------------------------------------|----------------|-------|
| `main`                                                             | Menu utama berulang: lihat denah, pesan tiket, rekap, selesai                | -                                              | `0`            | 1     |
| `bacaBulat(label, bawah, atas)`                                    | Membaca bilangan bulat dalam rentang sampai sah                              | label, batas bawah, batas atas                 | `int` yang sah | 2     |
| `tampilkanDenah(blok, harga, kapasitas, terisi, jumlah)`           | Mencetak daftar blok kursi bernomor beserta harga dan sisa kursi             | larik/jumlah dibaca (`const`)                  | `void`         | 2     |
| `layaniPemesanan(blok, harga, kapasitas, terisi, terjual, jumlah)` | Satu pelanggan: pilih blok berulang, cetak tiket, perbarui kursi dan terjual | `kapasitas`, `terisi`, `terjual` tanpa `const` | `void`         | 3     |
| `cetakTiket(blok, harga, pesan, jumlah)`                           | Mencetak rincian tiket yang dipesan dan mengembalikan totalnya               | tiga larik `const` dan jumlah                  | `int` total    | 3     |
| `cetakPendapatan(blok, harga, terjual, jumlah)`                    | Mencetak rekap penjualan tiap blok, total pendapatan, dan blok terlaris      | tiga larik `const` dan jumlah                  | `void`         | 2     |
| `indeksTerlaris(terjual, jumlah)`                                  | Mengembalikan indeks blok dengan jumlah kursi terjual terbanyak              | larik `const` dan jumlah                       | `int` indeks   | 2     |

## 5. Rencana tahap

1. Tahap 1 (kerangka): `main` lengkap, semua fungsi berupa stub. Dibangun, dijalankan, dan semua pilihan menu bisa dicoba.
2. Tahap 2: Rinci `bacaBulat`, `tampilkanDenah`, `cetakPendapatan`, dan `indeksTerlaris`. Menu 1 dan 3 sudah berfungsi.
3. Tahap 3: Rinci `layaniPemesanan` dan `cetakTiket`. Seluruh menu lengkap dan diuji menggunakan `contoh_masukan.txt`.

## 6. Uji yang direncanakan

- Pesan 2 kursi blok 1 (`15000`) dan 5 kursi blok 3 (`5000`): tiket `55000`, sisa blok 1 menjadi `8`.
- Minta 20 kursi saat sisa `8` lalu masukkan `8`, kemudian pilih blok 1 lagi saat sudah penuh: ditolak dan muncul pesan kursi penuh/habis.
- Ketik `abc` pada nomor blok: ditolak oleh `bacaBulat` tanpa *infinite loop*.
- Rekap pendapatan: blok 1 terjual `10`, blok 3 terjual `5`, total `175000`, terlaris blok 1 (`10 kursi`).