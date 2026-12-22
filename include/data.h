#pragma once

#include <QString>
#include <vector>

using namespace std;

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
    qint64 totalHarga = 0;
    Tanggal tanggal;
};

enum class KriteriaUrut {
    Nama,
    Harga,
    Stok
};

bool tanggalValid(const Tanggal &tanggal);
QString formatTanggal(const Tanggal &tanggal);
QString validasiBarang(const Barang &barang);
int cariDenganKode(const vector<Barang> &barang, const QString &kode);
bool namaSudahDipakai(const vector<Barang> &barang, const QString &nama,
                      const QString &kecualiKode = {});
vector<Barang> cariBarang(const vector<Barang> &barang, const QString &kataKunci);
bool urutkanBarang(vector<Barang> &barang, KriteriaUrut kriteria);
qint64 hitungTotalNilaiStok(const vector<Barang> &barang);
double hitungRataRataHarga(const vector<Barang> &barang);
vector<Barang> cariStokMenipis(const vector<Barang> &barang);
