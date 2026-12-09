#include "berkas.h"

#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QStringList>
#include <QTextStream>
#include <QSet>

using namespace std;

namespace {

bool angka(const QString &teks, int *nilai)
{
    bool ok = false;
    const int hasil = teks.toInt(&ok);
    if (ok) {
        *nilai = hasil;
    }
    return ok;
}

bool tanggalDariKolom(const QStringList &kolom, int awal, Tanggal *tanggal)
{
    return angka(kolom.at(awal), &tanggal->hari)
        && angka(kolom.at(awal + 1), &tanggal->bulan)
        && angka(kolom.at(awal + 2), &tanggal->tahun)
        && tanggalValid(*tanggal);
}

QString barisBarang(const Barang &item)
{
    return QStringList{item.kode, item.nama, item.kategori,
                       QString::number(item.harga), QString::number(item.stok),
                       QString::number(item.stokMinimum),
                       QString::number(item.tanggalMasuk.hari),
                       QString::number(item.tanggalMasuk.bulan),
                       QString::number(item.tanggalMasuk.tahun)}.join(QLatin1Char('|'));
}

QString barisTransaksi(const Transaksi &item)
{
    return QStringList{item.id, item.kodeBarang, QString::number(item.jumlah),
                       QString::number(item.totalHarga),
                       QString::number(item.tanggal.hari),
                       QString::number(item.tanggal.bulan),
                       QString::number(item.tanggal.tahun)}.join(QLatin1Char('|'));
}

bool tulisFile(const QString &path, const QStringList &baris, QString *pesanError)
{
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (pesanError) {
            *pesanError = QStringLiteral("Tidak dapat membuka %1: %2").arg(path, file.errorString());
        }
        return false;
    }
    QTextStream stream(&file);
    for (const QString &teks : baris) {
        stream << teks << '\n';
    }
    stream.flush();
    if (stream.status() != QTextStream::Ok || !file.commit()) {
        if (pesanError) {
            *pesanError = QStringLiteral("Gagal menyimpan %1: %2").arg(path, file.errorString());
        }
        return false;
    }
    return true;
}

} // namespace

HasilBaca Berkas::baca(const QString &folderData)
{
    HasilBaca hasil;
    QSet<QString> kodeBarang;
    QSet<QString> namaBarang;
    const QString pathBarang = QDir(folderData).filePath(QStringLiteral("barang.txt"));
    QFile fileBarang(pathBarang);
    if (fileBarang.exists()) {
        if (!fileBarang.open(QIODevice::ReadOnly | QIODevice::Text)) {
            hasil.peringatan << QStringLiteral("Tidak dapat membaca %1: %2")
                                    .arg(pathBarang, fileBarang.errorString());
        } else {
            QTextStream stream(&fileBarang);
            int nomorBaris = 0;
            while (!stream.atEnd()) {
                const QString baris = stream.readLine();
                ++nomorBaris;
                if (baris.trimmed().isEmpty()) {
                    hasil.peringatan << QStringLiteral("barang.txt baris %1: baris kosong dilewati.")
                                            .arg(nomorBaris);
                    continue;
                }
                const QStringList kolom = baris.split(QLatin1Char('|'), Qt::KeepEmptyParts);
                Barang item;
                bool formatValid = kolom.size() == 9;
                if (formatValid) {
                    item.kode = kolom.at(0).trimmed();
                    item.nama = kolom.at(1).trimmed();
                    item.kategori = kolom.at(2).trimmed();
                    formatValid = angka(kolom.at(3), &item.harga)
                        && angka(kolom.at(4), &item.stok)
                        && angka(kolom.at(5), &item.stokMinimum)
                        && tanggalDariKolom(kolom, 6, &item.tanggalMasuk);
                }
                if (!formatValid) {
                    hasil.peringatan << QStringLiteral("barang.txt baris %1: format, angka, atau tanggal tidak valid; dilewati.")
                                            .arg(nomorBaris);
                    continue;
                }
                const QString alasan = validasiBarang(item);
                if (!alasan.isEmpty()) {
                    hasil.peringatan << QStringLiteral("barang.txt baris %1 (%2): %3; dilewati.")
                                            .arg(nomorBaris).arg(item.kode, alasan);
                    continue;
                }
                const QString kodeKey = item.kode.toCaseFolded();
                const QString namaKey = item.nama.toCaseFolded();
                if (kodeBarang.contains(kodeKey)) {
                    hasil.peringatan << QStringLiteral("barang.txt baris %1: kode %2 duplikat; dilewati.")
                                            .arg(nomorBaris).arg(item.kode);
                    continue;
                }
                if (namaBarang.contains(namaKey)) {
                    hasil.peringatan << QStringLiteral("barang.txt baris %1: nama %2 duplikat; dilewati.")
                                            .arg(nomorBaris).arg(item.nama);
                    continue;
                }
                kodeBarang.insert(kodeKey);
                namaBarang.insert(namaKey);
                hasil.barang.push_back(item);
            }
        }
    }

    QSet<QString> idTransaksi;
    const QString pathTransaksi = QDir(folderData).filePath(QStringLiteral("transaksi.txt"));
    QFile fileTransaksi(pathTransaksi);
    if (fileTransaksi.exists()) {
        if (!fileTransaksi.open(QIODevice::ReadOnly | QIODevice::Text)) {
            hasil.peringatan << QStringLiteral("Tidak dapat membaca %1: %2")
                                    .arg(pathTransaksi, fileTransaksi.errorString());
        } else {
            QTextStream stream(&fileTransaksi);
            int nomorBaris = 0;
            while (!stream.atEnd()) {
                const QString baris = stream.readLine();
                ++nomorBaris;
                if (baris.trimmed().isEmpty()) {
                    hasil.peringatan << QStringLiteral("transaksi.txt baris %1: baris kosong dilewati.")
                                            .arg(nomorBaris);
                    continue;
                }
                const QStringList kolom = baris.split(QLatin1Char('|'), Qt::KeepEmptyParts);
                Transaksi item;
                bool valid = kolom.size() == 7;
                if (valid) {
                    item.id = kolom.at(0).trimmed();
                    item.kodeBarang = kolom.at(1).trimmed();
                    bool totalValid = false;
                    item.totalHarga = kolom.at(3).toLongLong(&totalValid);
                    valid = kolom.at(0).startsWith(QStringLiteral("TRX"), Qt::CaseInsensitive)
                        && kolom.at(0).size() <= 12
                        && kolom.at(1).startsWith(QStringLiteral("BRG"), Qt::CaseInsensitive)
                        && angka(kolom.at(2), &item.jumlah)
                        && totalValid && item.jumlah > 0 && item.totalHarga >= 0
                        && tanggalDariKolom(kolom, 4, &item.tanggal);
                }
                if (!valid) {
                    hasil.peringatan << QStringLiteral("transaksi.txt baris %1: format atau nilai tidak valid; dilewati.")
                                            .arg(nomorBaris);
                    continue;
                }
                const QString idKey = item.id.toCaseFolded();
                if (idTransaksi.contains(idKey)) {
                    hasil.peringatan << QStringLiteral("transaksi.txt baris %1: ID %2 duplikat; dilewati.")
                                            .arg(nomorBaris).arg(item.id);
                    continue;
                }
                idTransaksi.insert(idKey);
                hasil.transaksi.push_back(item);
            }
        }
    }
    return hasil;
}

bool Berkas::simpanBarang(const QString &folderData,
                          const vector<Barang> &barang,
                          QString *pesanError)
{
    if (!QDir().mkpath(folderData)) {
        if (pesanError) {
            *pesanError = QStringLiteral("Tidak dapat membuat folder %1.").arg(folderData);
        }
        return false;
    }
    QStringList baris;
    for (const Barang &item : barang) {
        baris << barisBarang(item);
    }
    return tulisFile(QDir(folderData).filePath(QStringLiteral("barang.txt")), baris, pesanError);
}

bool Berkas::simpanTransaksi(const QString &folderData,
                             const vector<Transaksi> &transaksi,
                             QString *pesanError)
{
    if (!QDir().mkpath(folderData)) {
        if (pesanError) {
            *pesanError = QStringLiteral("Tidak dapat membuat folder %1.").arg(folderData);
        }
        return false;
    }
    QStringList baris;
    for (const Transaksi &item : transaksi) {
        baris << barisTransaksi(item);
    }
    return tulisFile(QDir(folderData).filePath(QStringLiteral("transaksi.txt")), baris, pesanError);
}
