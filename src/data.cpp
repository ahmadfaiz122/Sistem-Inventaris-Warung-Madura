#include "data.h"

#include <QDate>
#include <algorithm>

using namespace std;

bool tanggalValid(const Tanggal &tanggal)
{
    return tanggal.tahun >= 2000 && tanggal.tahun <= 2100
        && QDate(tanggal.tahun, tanggal.bulan, tanggal.hari).isValid();
}

QString formatTanggal(const Tanggal &tanggal)
{
    return QStringLiteral("%1-%2-%3")
        .arg(tanggal.tahun, 4, 10, QLatin1Char('0'))
        .arg(tanggal.bulan, 2, 10, QLatin1Char('0'))
        .arg(tanggal.hari, 2, 10, QLatin1Char('0'));
}

QString validasiBarang(const Barang &barang)
{
    if (!barang.kode.startsWith(QStringLiteral("BRG"))
        || barang.kode.size() > 7 || barang.kode.size() <= 3) {
        return QStringLiteral("Kode harus diawali BRG dan panjangnya 4–7 karakter.");
    }
    for (const QChar karakter : barang.kode) {
        if (!karakter.isLetterOrNumber()) {
            return QStringLiteral("Kode hanya boleh berisi huruf dan angka.");
        }
    }
    if (barang.nama.trimmed().isEmpty() || barang.nama.size() > 29) {
        return QStringLiteral("Nama wajib diisi dan maksimal 29 karakter.");
    }
    if (barang.kategori.trimmed().isEmpty() || barang.kategori.size() > 14) {
        return QStringLiteral("Kategori wajib diisi dan maksimal 14 karakter.");
    }
    if (barang.nama.contains(QLatin1Char('|')) || barang.kategori.contains(QLatin1Char('|'))
        || barang.nama.contains(QLatin1Char('\n')) || barang.kategori.contains(QLatin1Char('\n'))
        || barang.nama.contains(QLatin1Char('\r')) || barang.kategori.contains(QLatin1Char('\r'))) {
        return QStringLiteral("Nama dan kategori tidak boleh mengandung pemisah | atau baris baru.");
    }
    if (barang.harga < 0 || barang.harga > 100000000) {
        return QStringLiteral("Harga harus berada di antara Rp0 dan Rp100.000.000.");
    }
    if (barang.stok < 0 || barang.stok > 10000
        || barang.stokMinimum < 0 || barang.stokMinimum > 10000) {
        return QStringLiteral("Stok dan batas minimum harus berada di antara 0 dan 10.000.");
    }
    if (!tanggalValid(barang.tanggalMasuk)) {
        return QStringLiteral("Tanggal masuk tidak valid (rentang tahun 2000–2100).");
    }
    return {};
}

int cariDenganKode(const vector<Barang> &barang, const QString &kode)
{
    for (int i = 0; i < static_cast<int>(barang.size()); ++i) {
        if (barang[static_cast<size_t>(i)].kode.compare(kode, Qt::CaseInsensitive) == 0) {
            return i;
        }
    }
    return -1;
}

bool namaSudahDipakai(const vector<Barang> &barang, const QString &nama,
                      const QString &kecualiKode)
{
    for (const Barang &item : barang) {
        const bool samaKode = !kecualiKode.isEmpty()
            && item.kode.compare(kecualiKode, Qt::CaseInsensitive) == 0;
        if (!samaKode && item.nama.compare(nama.trimmed(), Qt::CaseInsensitive) == 0) {
            return true;
        }
    }
    return false;
}

vector<Barang> cariBarang(const vector<Barang> &barang, const QString &kataKunci)
{
    const QString kata = kataKunci.trimmed();
    if (kata.isEmpty()) {
        return barang;
    }
    vector<Barang> hasil;
    for (const Barang &item : barang) {
        if (item.kode.contains(kata, Qt::CaseInsensitive)
            || item.nama.contains(kata, Qt::CaseInsensitive)
            || item.kategori.contains(kata, Qt::CaseInsensitive)) {
            hasil.push_back(item);
        }
    }
    return hasil;
}

// Ffungsi untuk mengurutkan barang berdasarkan kriteria tertentu (Nama, Harga, atau Stok).

bool urutkanBarang(vector<Barang> &barang, KriteriaUrut kriteria)
{
    if (kriteria != KriteriaUrut::Nama
        && kriteria != KriteriaUrut::Harga
        && kriteria != KriteriaUrut::Stok) {
        return false;
    }

    sort(barang.begin(), barang.end(), [kriteria](const Barang &a, const Barang &b) {
        switch (kriteria) {
        case KriteriaUrut::Harga:
            return a.harga == b.harga ? a.nama.compare(b.nama, Qt::CaseInsensitive) < 0
                                      : a.harga < b.harga;
        case KriteriaUrut::Stok:
            return a.stok == b.stok ? a.nama.compare(b.nama, Qt::CaseInsensitive) < 0
                                    : a.stok < b.stok;
        case KriteriaUrut::Nama:
            return a.nama.compare(b.nama, Qt::CaseInsensitive) < 0;
        }
        return false;
    });

    return true;
}

// qint64 definisi nama lain untuk tipe data bilangan bulat yang digunakan untuk menghindari overflow saat menghitung total nilai stok.

qint64 hitungTotalNilaiStok(const vector<Barang> &barang)
{
    qint64 total = 0;
    for (const Barang &item : barang) {
        total += static_cast<qint64>(item.harga) * item.stok;
    }
    return total;
}

double hitungRataRataHarga(const vector<Barang> &barang)
{
    if (barang.empty()) {
        return 0.0;
    }
    qint64 total = 0;
    for (const Barang &item : barang) {
        total += item.harga;
    }
    return static_cast<double>(total) / static_cast<double>(barang.size());
}

vector<Barang> cariStokMenipis(const vector<Barang> &barang)
{
    vector<Barang> hasil;
    for (const Barang &item : barang) {
        if (item.stok <= item.stokMinimum) {
            hasil.push_back(item);
        }
    }
    urutkanBarang(hasil, KriteriaUrut::Stok);
    return hasil;
}
