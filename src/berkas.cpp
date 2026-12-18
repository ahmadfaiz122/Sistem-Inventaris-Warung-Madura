#include "berkas.h"

#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QSet>
#include <QStringList>
#include <QTextStream>

using namespace std;

namespace {

// Mengubah teks menjadi bilangan bulat. Nilai keluaran diisi hanya jika konversi berhasil.
bool ubahTeksMenjadiAngka(const QString &teks, int *angka)
{
    bool berhasilDiubah = false;
    const int hasil = teks.toInt(&berhasilDiubah);

    if (berhasilDiubah) {
        *angka = hasil;
    }

    return berhasilDiubah;
}

// Membaca tiga kolom tanggal (hari, bulan, tahun), lalu memastikan tanggalnya benar.
bool isiTanggal(const QStringList &kolom, int posisiAwal, Tanggal *tanggal)
{
    bool angkaValid = ubahTeksMenjadiAngka(kolom.at(posisiAwal), &tanggal->hari);
    angkaValid = angkaValid
        && ubahTeksMenjadiAngka(kolom.at(posisiAwal + 1), &tanggal->bulan);
    angkaValid = angkaValid
        && ubahTeksMenjadiAngka(kolom.at(posisiAwal + 2), &tanggal->tahun);

    return angkaValid && tanggalValid(*tanggal);
}

// Mengubah satu barang menjadi satu baris teks dengan kolom yang dipisahkan tanda |.
QString ubahBarangMenjadiBaris(const Barang &barang)
{
    QStringList kolom;
    kolom << barang.kode
          << barang.nama
          << barang.kategori
          << QString::number(barang.harga)
          << QString::number(barang.stok)
          << QString::number(barang.stokMinimum)
          << QString::number(barang.tanggalMasuk.hari)
          << QString::number(barang.tanggalMasuk.bulan)
          << QString::number(barang.tanggalMasuk.tahun);

    return kolom.join(QLatin1Char('|'));
}

// Mengubah satu transaksi menjadi format baris yang disimpan di transaksi.txt.
QString ubahTransaksiMenjadiBaris(const Transaksi &transaksi)
{
    QStringList kolom;
    kolom << transaksi.id
          << transaksi.kodeBarang
          << QString::number(transaksi.jumlah)
          << QString::number(transaksi.totalHarga)
          << QString::number(transaksi.tanggal.hari)
          << QString::number(transaksi.tanggal.bulan)
          << QString::number(transaksi.tanggal.tahun);

    return kolom.join(QLatin1Char('|'));
}

// Menulis semua baris ke file. QSaveFile membantu mencegah file lama rusak jika penyimpanan gagal.
bool tulisBarisKeFile(const QString &path,
                      const QStringList &baris,
                      QString *pesanError)
{
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (pesanError != nullptr) {
            *pesanError = QStringLiteral("Tidak dapat membuka %1: %2")
                              .arg(path, file.errorString());
        }
        return false;
    }

    QTextStream stream(&file);
    for (const QString &teksBaris : baris) {
        stream << teksBaris << '\n';
    }
    stream.flush();

    if (stream.status() != QTextStream::Ok || !file.commit()) {
        if (pesanError != nullptr) {
            *pesanError = QStringLiteral("Gagal menyimpan %1: %2")
                              .arg(path, file.errorString());
        }
        return false;
    }

    return true;
}

// Membaca barang.txt, memeriksa setiap baris, lalu menyimpan barang yang valid ke hasil.
void bacaBarang(const QString &path, HasilBaca *hasil)
{
    QFile file(path);
    if (!file.exists()) {
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        hasil->peringatan << QStringLiteral("Tidak dapat membaca %1: %2")
                                 .arg(path, file.errorString());
        return;
    }

    QSet<QString> kodeYangSudahDibaca;
    QSet<QString> namaYangSudahDibaca;
    QTextStream stream(&file);
    int nomorBaris = 0;

    while (!stream.atEnd()) {
        const QString teksBaris = stream.readLine();
        ++nomorBaris;

        if (teksBaris.trimmed().isEmpty()) {
            hasil->peringatan
                << QStringLiteral("barang.txt baris %1: baris kosong dilewati.")
                       .arg(nomorBaris);
            continue;
        }

        const QStringList kolom = teksBaris.split(QLatin1Char('|'), Qt::KeepEmptyParts);
        Barang barang;
        bool formatValid = kolom.size() == 9;

        if (formatValid) {
            barang.kode = kolom.at(0).trimmed();
            barang.nama = kolom.at(1).trimmed();
            barang.kategori = kolom.at(2).trimmed();

            formatValid = ubahTeksMenjadiAngka(kolom.at(3), &barang.harga)
                && ubahTeksMenjadiAngka(kolom.at(4), &barang.stok)
                && ubahTeksMenjadiAngka(kolom.at(5), &barang.stokMinimum)
                && isiTanggal(kolom, 6, &barang.tanggalMasuk);
        }

        if (!formatValid) {
            hasil->peringatan
                << QStringLiteral("barang.txt baris %1: format, angka, atau tanggal tidak valid; dilewati.")
                       .arg(nomorBaris);
            continue;
        }

        const QString alasan = validasiBarang(barang);
        if (!alasan.isEmpty()) {
            hasil->peringatan
                << QStringLiteral("barang.txt baris %1 (%2): %3; dilewati.")
                       .arg(nomorBaris)
                       .arg(barang.kode, alasan);
            continue;
        }

        const QString kodeUntukDicek = barang.kode.toCaseFolded();
        const QString namaUntukDicek = barang.nama.toCaseFolded();

        if (kodeYangSudahDibaca.contains(kodeUntukDicek)) {
            hasil->peringatan
                << QStringLiteral("barang.txt baris %1: kode %2 duplikat; dilewati.")
                       .arg(nomorBaris)
                       .arg(barang.kode);
            continue;
        }

        if (namaYangSudahDibaca.contains(namaUntukDicek)) {
            hasil->peringatan
                << QStringLiteral("barang.txt baris %1: nama %2 duplikat; dilewati.")
                       .arg(nomorBaris)
                       .arg(barang.nama);
            continue;
        }

        kodeYangSudahDibaca.insert(kodeUntukDicek);
        namaYangSudahDibaca.insert(namaUntukDicek);
        hasil->barang.push_back(barang);
    }
}

// Membaca transaksi.txt dan melewati baris yang formatnya salah atau ID-nya berulang.
void bacaTransaksi(const QString &path, HasilBaca *hasil)
{
    QFile file(path);
    if (!file.exists()) {
        return;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        hasil->peringatan << QStringLiteral("Tidak dapat membaca %1: %2")
                                 .arg(path, file.errorString());
        return;
    }

    QSet<QString> idYangSudahDibaca;
    QTextStream stream(&file);
    int nomorBaris = 0;

    while (!stream.atEnd()) {
        const QString teksBaris = stream.readLine();
        ++nomorBaris;

        if (teksBaris.trimmed().isEmpty()) {
            hasil->peringatan
                << QStringLiteral("transaksi.txt baris %1: baris kosong dilewati.")
                       .arg(nomorBaris);
            continue;
        }

        const QStringList kolom = teksBaris.split(QLatin1Char('|'), Qt::KeepEmptyParts);
        Transaksi transaksi;
        bool formatValid = kolom.size() == 7;

        if (formatValid) {
            transaksi.id = kolom.at(0).trimmed();
            transaksi.kodeBarang = kolom.at(1).trimmed();

            bool totalHargaValid = false;
            transaksi.totalHarga = kolom.at(3).toLongLong(&totalHargaValid);

            formatValid = kolom.at(0).startsWith(QStringLiteral("TRX"),
                                                 Qt::CaseInsensitive)
                && kolom.at(0).size() <= 12
                && kolom.at(1).startsWith(QStringLiteral("BRG"),
                                          Qt::CaseInsensitive)
                && ubahTeksMenjadiAngka(kolom.at(2), &transaksi.jumlah)
                && totalHargaValid
                && transaksi.jumlah > 0
                && transaksi.totalHarga >= 0
                && isiTanggal(kolom, 4, &transaksi.tanggal);
        }

        if (!formatValid) {
            hasil->peringatan
                << QStringLiteral("transaksi.txt baris %1: format atau nilai tidak valid; dilewati.")
                       .arg(nomorBaris);
            continue;
        }

        const QString idUntukDicek = transaksi.id.toCaseFolded();
        if (idYangSudahDibaca.contains(idUntukDicek)) {
            hasil->peringatan
                << QStringLiteral("transaksi.txt baris %1: ID %2 duplikat; dilewati.")
                       .arg(nomorBaris)
                       .arg(transaksi.id);
            continue;
        }

        idYangSudahDibaca.insert(idUntukDicek);
        hasil->transaksi.push_back(transaksi);
    }
}

// Memastikan folder data tersedia sebelum program menulis file.
bool siapkanFolderData(const QString &folderData, QString *pesanError)
{
    if (QDir().mkpath(folderData)) {
        return true;
    }

    if (pesanError != nullptr) {
        *pesanError = QStringLiteral("Tidak dapat membuat folder %1.")
                          .arg(folderData);
    }
    return false;
}

} // namespace

// Membaca kedua file data dan mengembalikan barang, transaksi, serta daftar peringatan.
HasilBaca Berkas::baca(const QString &folderData)
{
    HasilBaca hasil;
    const QString pathBarang = QDir(folderData).filePath(QStringLiteral("barang.txt"));
    const QString pathTransaksi = QDir(folderData).filePath(QStringLiteral("transaksi.txt"));

    bacaBarang(pathBarang, &hasil);
    bacaTransaksi(pathTransaksi, &hasil);

    return hasil;
}

// Menyimpan seluruh daftar barang ke data/barang.txt.
bool Berkas::simpanBarang(const QString &folderData,
                          const vector<Barang> &barang,
                          QString *pesanError)
{
    if (!siapkanFolderData(folderData, pesanError)) {
        return false;
    }

    QStringList baris;
    for (const Barang &item : barang) {
        baris << ubahBarangMenjadiBaris(item);
    }

    const QString path = QDir(folderData).filePath(QStringLiteral("barang.txt"));
    return tulisBarisKeFile(path, baris, pesanError);
}

// Menyimpan seluruh riwayat transaksi ke data/transaksi.txt.
bool Berkas::simpanTransaksi(const QString &folderData,
                             const vector<Transaksi> &transaksi,
                             QString *pesanError)
{
    if (!siapkanFolderData(folderData, pesanError)) {
        return false;
    }

    QStringList baris;
    for (const Transaksi &item : transaksi) {
        baris << ubahTransaksiMenjadiBaris(item);
    }

    const QString path = QDir(folderData).filePath(QStringLiteral("transaksi.txt"));
    return tulisBarisKeFile(path, baris, pesanError);
}
