# Sistem Inventaris Warung Madura

Aplikasi desktop berbasis **C++17** dan **Qt 6 (Widgets)** untuk mengelola inventaris toko kelontong (Warung Madura): mencatat barang, memantau stok, mencatat penjualan, dan melihat statistik. Data disimpan di berkas teks sehingga tetap ada setelah aplikasi ditutup.

Proyek UAS mata kuliah **Dasar Pemrograman**, Prodi S1 Kecerdasan Artifisial, Universitas Negeri Surabaya (UNESA). Merupakan pengembangan dari versi konsol pada UTS.

## Daftar Isi

1. [Latar Belakang](#latar-belakang)
2. [Fitur](#fitur)
3. [Struktur Proyek](#struktur-proyek)
4. [Instalasi dan Menjalankan](#instalasi-dan-menjalankan)
5. [Cara Penggunaan](#cara-penggunaan)
6. [Format Berkas Data](#format-berkas-data)
7. [Validasi Data](#validasi-data)
8. [Struktur Data](#struktur-data)
9. [Penjelasan Modul dan Fungsi](#penjelasan-modul-dan-fungsi)
10. [Batasan Program](#batasan-program)
11. [Anggota Kelompok](#anggota-kelompok)

## Latar Belakang

Warung Madura menjual banyak jenis barang dengan harga dan stok yang terus berubah. Pencatatan manual di buku tulis menyulitkan pemilik: sulit mencari barang, menghitung nilai stok, mengetahui stok yang hampir habis, dan data mudah ganda atau hilang. Aplikasi ini menyelesaikannya dengan pencarian instan, pengurutan, validasi input, perhitungan otomatis, dan penyimpanan ke berkas.

## Fitur

| No | Fitur | Deskripsi |
|----|-------|-----------|
| 1 | Tambah barang | Form dengan validasi kode, nama, kategori, harga, stok, stok minimum, dan tanggal masuk |
| 2 | Tampilkan, cari, urutkan | Tabel barang; pencarian langsung saat mengetik (kode/nama/kategori, tidak peka huruf besar/kecil); urut menurut nama, harga, atau stok |
| 3 | Ubah dan hapus | Ubah data barang terpilih (atau klik dua kali pada baris); hapus dengan konfirmasi |
| 4 | Transaksi penjualan | Pilih barang dan jumlah, stok berkurang otomatis, total harga dihitung, ID transaksi (`TRX001`, `TRX002`, ...) dibuat otomatis |
| 5 | Statistik dan peringatan stok | Kartu ringkasan (jenis barang, total nilai stok, rata-rata harga, barang termahal, stok paling sedikit) serta daftar **Perlu Restok** untuk barang dengan stok ≤ stok minimum |
| 6 | Penyimpanan | Data ditulis ke berkas setelah setiap perubahan, tombol **Simpan sekarang**, dan konfirmasi simpan saat jendela ditutup |
| 7 | Riwayat penjualan | Tab khusus yang menampilkan semua transaksi |

Saat dibuka, aplikasi memeriksa setiap baris berkas. Baris yang rusak atau duplikat dilewati dan alasannya ditampilkan dalam satu dialog peringatan.

## Struktur Proyek

```
.
├── CMakeLists.txt
├── README.md
├── data/
│   ├── barang.txt          # data barang
│   └── transaksi.txt       # riwayat penjualan
├── include/
│   ├── data.h              # struct Tanggal, Barang, Transaksi, dan fungsi logika
│   └── berkas.h            # kelas Berkas (baca/simpan berkas)
└── src/
    ├── main.cpp            # titik masuk aplikasi
    ├── data.cpp            # validasi, cari, urut, statistik
    ├── berkas.cpp          # file I/O dan parsing
    ├── jendelautama.h      # kelas JendelaUtama (GUI)
    └── jendelautama.cpp
```

> Aplikasi membaca folder `data/` **relatif terhadap direktori tempat program dijalankan**. Jalankan dari folder utama proyek. Folder akan dibuat otomatis saat menyimpan jika belum ada.

## Instalasi dan Menjalankan

### Prasyarat

- Kompilator C++ yang mendukung C++17
- **CMake** 3.16 atau lebih baru
- **Qt 6** (modul Widgets)

### Ubuntu / Debian

```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/inventaris
```

### Windows

1. Pasang Qt 6 lewat Qt Online Installer (pilih kit yang sesuai, mis. MSVC 2022 64-bit).
2. Pasang Visual Studio 2022 dengan workload *Desktop development with C++*, serta CMake.
3. Buka Developer PowerShell di folder proyek (ganti path Qt sesuai instalasi Anda):

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2022_64"
cmake --build build --config Release
$env:PATH = "C:\Qt\6.x.x\msvc2022_64\bin;$env:PATH"
.\build\Release\inventaris.exe
```

## Cara Penggunaan

Jendela utama terdiri dari:

- **Kartu statistik** di bagian atas.
- **Tab Barang**: tabel barang dengan kotak pencarian, pilihan urutan (Nama/Harga/Stok), serta tombol *+ Tambah barang*, *Ubah*, dan *Hapus*.
- **Tab Riwayat penjualan**: daftar seluruh transaksi.
- **Panel kanan**: form *Tambah / Ubah Barang*, form *Transaksi Penjualan*, dan daftar *Perlu Restok*.

Langkah umum:

1. **Menambah barang**: isi form di panel kanan lalu klik *Simpan barang*. Kesalahan input ditampilkan lewat pesan peringatan.
2. **Mengubah barang**: pilih baris di tabel, klik *Ubah* (atau klik dua kali baris), edit di form, lalu *Simpan barang*.
3. **Menghapus barang**: pilih baris, klik *Hapus*, lalu konfirmasi.
4. **Mencari**: ketik di kotak pencarian, tabel langsung tersaring.
5. **Menjual barang**: pilih barang dan jumlah di *Transaksi Penjualan*, lalu klik *Proses penjualan*. Penjualan ditolak jika jumlah melebihi stok.
6. **Keluar**: saat jendela ditutup, pilih *Simpan dan keluar*, *Keluar* (tanpa menyimpan), atau *Batal*.

## Format Berkas Data

Satu baris satu data, kolom dipisahkan tanda `|`.

**`data/barang.txt`**

```
kode|nama|kategori|harga|stok|stokMinimum|hari|bulan|tahun
```

```
BRG001|Beras Premium 5kg|Sembako|75000|20|5|9|12|2026
BRG002|Teh Tarik|Minuman|7000|30|8|9|12|2026
```

**`data/transaksi.txt`**

```
id|kodeBarang|jumlah|totalHarga|hari|bulan|tahun
```

```
TRX001|BRG004|5|17500|20|11|2026
TRX002|BRG001|1|75000|9|12|2026
```

## Validasi Data

| Field | Aturan |
|-------|--------|
| Kode | Diawali `BRG`, hanya huruf/angka, panjang 4 sampai 7 karakter, unik (tidak peka huruf besar/kecil) |
| Nama | Wajib diisi, maksimal 29 karakter, tidak boleh dobel, tidak boleh mengandung `\|` atau baris baru |
| Kategori | Wajib diisi, maksimal 14 karakter, tidak boleh mengandung `\|` atau baris baru |
| Harga | Bilangan bulat 0 sampai 100.000.000 |
| Stok dan stok minimum | Bilangan bulat 0 sampai 10.000 |
| Tanggal masuk | Tanggal kalender valid, tahun 2000 sampai 2100 |
| Transaksi | ID diawali `TRX` dan unik, jumlah > 0, total ≥ 0, tanggal valid |

## Struktur Data

```cpp
struct Tanggal {
    int hari = 1;
    int bulan = 1;
    int tahun = 2026;
};

struct Barang {
    QString kode;
    QString nama;
    QString kategori;
    int harga = 0;
    int stok = 0;
    int stokMinimum = 0;
    Tanggal tanggalMasuk;
};

struct Transaksi {
    QString id;
    QString kodeBarang;
    int jumlah = 0;
    qint64 totalHarga = 0;   // jumlah × harga saat transaksi
    Tanggal tanggal;
};
```

Data disimpan dalam `std::vector<Barang>` dan `std::vector<Transaksi>`.

## Penjelasan Modul dan Fungsi

### `data.h` / `data.cpp`: logika data

| Fungsi | Kegunaan |
|--------|----------|
| `tanggalValid` | Memeriksa tanggal kalender dan rentang tahun |
| `formatTanggal` | Mengubah tanggal menjadi teks `yyyy-MM-dd` |
| `validasiBarang` | Memeriksa semua aturan satu barang; mengembalikan pesan error (kosong jika valid) |
| `cariDenganKode` | Mengembalikan indeks barang berdasarkan kode, atau -1 |
| `namaSudahDipakai` | Memeriksa nama ganda (dengan opsi mengecualikan satu kode saat mengubah) |
| `cariBarang` | Menyaring barang berdasarkan kode/nama/kategori |
| `urutkanBarang` | Mengurutkan menurut nama, harga, atau stok (naik) |
| `hitungTotalNilaiStok` | Menjumlahkan harga × stok semua barang |
| `hitungRataRataHarga` | Menghitung rata-rata harga satuan |
| `cariStokMenipis` | Mengumpulkan barang dengan stok ≤ stok minimum, terurut menurut stok |

### `berkas.h` / `berkas.cpp`: file I/O

| Fungsi | Kegunaan |
|--------|----------|
| `Berkas::baca` | Membaca `barang.txt` dan `transaksi.txt`, melewati baris rusak/duplikat, mengembalikan data valid beserta daftar peringatan |
| `Berkas::simpanBarang` | Menulis seluruh barang ke `barang.txt` |
| `Berkas::simpanTransaksi` | Menulis seluruh transaksi ke `transaksi.txt` |

### `jendelautama.h` / `jendelautama.cpp`: antarmuka (Qt)

Kelas `JendelaUtama` (turunan `QMainWindow`) membangun GUI dan menghubungkan tombol ke fungsi logika.

| Tombol / peristiwa | Fungsi yang dipanggil |
|--------------------|-----------------------|
| Program dibuka | `muatData()` → `Berkas::baca` |
| Mengetik di kotak cari / ganti urutan | `perbaruiTabelBarang()` → `cariBarang`, `urutkanBarang` |
| + Tambah barang / Ubah | `mulaiTambah()` / `mulaiUbah()` |
| Simpan barang | `simpanFormBarang()` → `validasiBarang`, `cariDenganKode`, `namaSudahDipakai`, `simpanSemua()` |
| Hapus | `hapusPilihan()` → konfirmasi, hapus, `simpanSemua()` |
| Proses penjualan | `prosesPenjualan()` → cek stok, kurangi stok, catat transaksi, `simpanSemua()` |
| Simpan sekarang / tutup jendela | `simpanSemua()` / `closeEvent()` |
| Pembaruan statistik | `perbaruiStatistik()`, `perbaruiDaftarStokMenipis()` |

### Konsep yang dipakai

- `struct` bersarang (`Barang` berisi `Tanggal`)
- `std::vector`, `std::sort`, dan pencarian linear
- File I/O dengan `QFile` dan `QTextStream`, parsing dengan pemisah `|`
- Validasi input dan penanganan data rusak
- Pemrograman modular (header/implementasi terpisah) dan CMake
- Qt Widgets: `QMainWindow`, `QTabWidget`, `QTableWidget`, `QLineEdit`, `QComboBox`, `QSpinBox`, `QDateEdit`, `QMessageBox`, mekanisme signal-slot

## Batasan Program

- Data dibaca dari folder `data/` relatif terhadap direktori kerja saat program dijalankan.
- Nama dan kategori tidak boleh mengandung karakter `|` karena dipakai sebagai pemisah berkas.
- Pengurutan hanya naik (ascending).
- Satu transaksi mencatat satu jenis barang.
- Belum ada fitur login atau pembedaan hak akses pengguna.

## Anggota Kelompok

| Nama | NIM | Peran utama |
|------|-----|-------------|
| Ahmad Faiz Abdillah | 26032014016 | Drafting code, arsitektur dan logika C++ |
| Achmad Airlangga Justitia Yuansyah | 26032014017 | Arsitektur data dan logika backend (berkas & kalkulasi) |
| Masayu Dwi Ajeng Putri Wijaya | 26032014062 | Perancang dan pengembang antarmuka GUI (integrasi tombol) |
