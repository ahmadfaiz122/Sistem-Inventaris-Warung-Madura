#pragma once

#include "data.h"

#include <QMainWindow>
#include <QString>
#include <vector>

using namespace std;

class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QSpinBox;
class QTableWidget;

class JendelaUtama : public QMainWindow
{
public:
    explicit JendelaUtama(QWidget *parent = nullptr);

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void buatAntarmuka();
    void muatData();
    bool simpanSemua();
    void perbaruiTabelBarang();
    void perbaruiTabelTransaksi();
    void perbaruiStatistik();
    void perbaruiDaftarStokMenipis();
    void perbaruiPilihanBarang();
    void mulaiTambah();
    void mulaiUbah();
    void hapusPilihan();
    void simpanFormBarang();
    void bersihkanFormBarang();
    void perbaruiRincianPenjualan();
    void prosesPenjualan();
    void tampilkanStatus(const QString &pesan);
    QString kodeTerpilih() const;

    QString m_folderData;
    vector<Barang> m_barang;
    vector<Transaksi> m_transaksi;
    QString m_kodeSedangDiedit;

    QLineEdit *m_pencarian = nullptr;
    QComboBox *m_pengurutan = nullptr;
    QTableWidget *m_tabelBarang = nullptr;
    QTableWidget *m_tabelTransaksi = nullptr;
    QTableWidget *m_tabelStokMenipis = nullptr;
    QLineEdit *m_kodeInput = nullptr;
    QLineEdit *m_namaInput = nullptr;
    QComboBox *m_kategoriInput = nullptr;
    QSpinBox *m_hargaInput = nullptr;
    QSpinBox *m_stokInput = nullptr;
    QSpinBox *m_minimumInput = nullptr;
    QDateEdit *m_tanggalInput = nullptr;
    QComboBox *m_barangJual = nullptr;
    QSpinBox *m_jumlahJual = nullptr;
    QLabel *m_rincianJual = nullptr;
    QLabel *m_status = nullptr;
    QLabel *m_jumlahLabel = nullptr;
    QLabel *m_totalStokLabel = nullptr;
    QLabel *m_rataHargaLabel = nullptr;
    QLabel *m_termahalLabel = nullptr;
    QLabel *m_stokTerendahLabel = nullptr;
};
