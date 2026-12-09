#pragma once

#include "data.h"

#include <QString>
#include <QStringList>
#include <vector>

using namespace std;

struct HasilBaca {
    vector<Barang> barang;
    vector<Transaksi> transaksi;
    QStringList peringatan;
};

class Berkas
{
public:
    static HasilBaca baca(const QString &folderData);
    static bool simpanBarang(const QString &folderData,
                             const vector<Barang> &barang,
                             QString *pesanError = nullptr);
    static bool simpanTransaksi(const QString &folderData,
                                const vector<Transaksi> &transaksi,
                                QString *pesanError = nullptr);
};
