#include "jendelautama.h"

#include "berkas.h"

#include <QAbstractItemView>
#include <QCloseEvent>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDir>
#include <QFormLayout>
#include <QFrame>
#include <QGroupBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QSplitter>
#include <QStatusBar>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>
#include <algorithm>

using namespace std;

namespace {

QString rupiah(qint64 nilai)
{
    return QStringLiteral("Rp %1")
        .arg(QLocale(QLocale::Indonesian, QLocale::Indonesia).toString(nilai));
}

QString rupiahRata(double nilai)
{
    return QStringLiteral("Rp %1")
        .arg(QLocale(QLocale::Indonesian, QLocale::Indonesia).toString(nilai, 'f', 2));
}

QLabel *buatJudul(const QString &teks, QWidget *parent = nullptr)
{
    auto *label = new QLabel(teks, parent);
    label->setObjectName(QStringLiteral("sectionTitle"));
    return label;
}

QTableWidget *buatTabel(const QStringList &kolom, QWidget *parent = nullptr)
{
    auto *tabel = new QTableWidget(0, kolom.size(), parent);
    tabel->setHorizontalHeaderLabels(kolom);
    tabel->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabel->setSelectionMode(QAbstractItemView::SingleSelection);
    tabel->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabel->setAlternatingRowColors(true);
    tabel->setShowGrid(false);
    tabel->verticalHeader()->setVisible(false);
    tabel->verticalHeader()->setDefaultSectionSize(38);
    tabel->horizontalHeader()->setStretchLastSection(true);
    tabel->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    tabel->horizontalHeader()->setMinimumSectionSize(70);
    return tabel;
}

QFrame *buatKartu(const QString &judul, QLabel **nilai, const QString &objectName,
                  QWidget *parent)
{
    auto *kartu = new QFrame(parent);
    kartu->setObjectName(QStringLiteral("statCard"));
    auto *layout = new QVBoxLayout(kartu);
    layout->setContentsMargins(16, 13, 16, 14);
    layout->setSpacing(6);
    auto *labelJudul = new QLabel(judul, kartu);
    labelJudul->setObjectName(QStringLiteral("statTitle"));
    *nilai = new QLabel(QStringLiteral("—"), kartu);
    (*nilai)->setObjectName(objectName);
    (*nilai)->setWordWrap(true);
    layout->addWidget(labelJudul);
    layout->addWidget(*nilai);
    return kartu;
}

QPushButton *buatTombol(const QString &teks, const QString &objectName = {},
                        QWidget *parent = nullptr)
{
    auto *tombol = new QPushButton(teks, parent);
    if (!objectName.isEmpty()) {
        tombol->setObjectName(objectName);
    }
    return tombol;
}

} // namespace

JendelaUtama::JendelaUtama(QWidget *parent)
    : QMainWindow(parent),
      m_folderData(QDir::current().filePath(QStringLiteral("data")))
{
    setWindowTitle(QStringLiteral("Sistem Inventaris Warung Madura"));
    resize(1400, 900);
    setMinimumSize(1080, 720);
    setStyleSheet(QStringLiteral(
        "QMainWindow, QWidget { background: #f4f6f3; color: #17231e; "
        "font-family: 'Noto Sans', 'Segoe UI', sans-serif; font-size: 13px; }"
        "QLabel#appTitle { font-size: 25px; font-weight: 750; color: #15382b; }"
        "QLabel#appSubtitle { color: #64746c; font-size: 13px; }"
        "QLabel#sectionTitle { font-size: 16px; font-weight: 700; color: #18392d; }"
        "QLabel#statTitle { color: #63746b; font-size: 12px; }"
        "QLabel#statValue { color: #163d2d; font-size: 19px; font-weight: 750; }"
        "QLabel#statValueSmall { color: #163d2d; font-size: 15px; font-weight: 700; }"
        "QFrame#statCard, QGroupBox, QFrame#surface { background: #ffffff; "
        "border: 1px solid #e1e9e3; border-radius: 12px; }"
        "QGroupBox { margin-top: 12px; padding: 14px 12px 12px; font-weight: 700; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 5px; "
        "color: #18392d; }"
        "QLineEdit, QComboBox, QSpinBox, QDateEdit { background: #ffffff; "
        "border: 1px solid #d5dfd8; border-radius: 7px; padding: 8px; min-height: 20px; }"
        "QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDateEdit:focus { "
        "border: 1px solid #36845c; }"
        "QPushButton { background: #edf3ee; border: 1px solid #d9e5dc; "
        "border-radius: 7px; padding: 8px 13px; color: #214532; font-weight: 650; }"
        "QPushButton:hover { background: #e0ede3; }"
        "QPushButton#primaryButton { background: #247449; border-color: #247449; color: white; }"
        "QPushButton#primaryButton:hover { background: #1d603c; }"
        "QPushButton#dangerButton { color: #a33b37; background: #fff4f2; "
        "border-color: #f0d7d3; }"
        "QTableWidget { background: white; alternate-background-color: #f8faf8; "
        "border: 0; border-radius: 8px; selection-background-color: #dceee1; "
        "selection-color: #163d2d; }"
        "QHeaderView::section { background: #f0f5f1; color: #51645a; "
        "padding: 9px 7px; border: 0; border-bottom: 1px solid #e3ebe5; font-weight: 700; }"
        "QTabWidget::pane { background: white; border: 1px solid #e2e9e3; "
        "border-radius: 9px; top: -1px; }"
        "QTabBar::tab { background: transparent; padding: 9px 14px; color: #617168; }"
        "QTabBar::tab:selected { color: #1c6b42; border-bottom: 2px solid #27814d; "
        "font-weight: 700; }"
        "QStatusBar { background: #edf3ee; color: #496052; }"
        "QScrollArea { border: 0; background: transparent; }"));
    buatAntarmuka();
    muatData();
}

void JendelaUtama::buatAntarmuka()
{
    auto *pusat = new QWidget(this);
    auto *utama = new QVBoxLayout(pusat);
    utama->setContentsMargins(22, 19, 22, 14);
    utama->setSpacing(15);

    auto *header = new QHBoxLayout;
    auto *identitas = new QVBoxLayout;
    auto *judul = new QLabel(QStringLiteral("Inventaris Warung Madura"), pusat);
    judul->setObjectName(QStringLiteral("appTitle"));
    auto *subjudul = new QLabel(
        QStringLiteral("Kelola barang, pantau stok, dan catat penjualan dalam satu tempat."),
        pusat);
    subjudul->setObjectName(QStringLiteral("appSubtitle"));
    identitas->addWidget(judul);
    identitas->addWidget(subjudul);
    header->addLayout(identitas);
    header->addStretch();
    auto *tombolSimpan = buatTombol(QStringLiteral("Simpan sekarang"), QString(), pusat);
    header->addWidget(tombolSimpan);
    utama->addLayout(header);
    connect(tombolSimpan, &QPushButton::clicked, this, [this] {
        if (simpanSemua()) {
            const QString pesan = QStringLiteral("Data barang dan transaksi berhasil disimpan.");
            tampilkanStatus(pesan);
            QMessageBox::information(this, QStringLiteral("Penyimpanan berhasil"), pesan);
        }
    });

    auto *kartuStatistik = new QHBoxLayout;
    kartuStatistik->setSpacing(11);
    kartuStatistik->addWidget(buatKartu(QStringLiteral("JENIS BARANG"), &m_jumlahLabel,
                                        QStringLiteral("statValue"), pusat));
    kartuStatistik->addWidget(buatKartu(QStringLiteral("TOTAL NILAI STOK"), &m_totalStokLabel,
                                        QStringLiteral("statValue"), pusat));
    kartuStatistik->addWidget(buatKartu(QStringLiteral("RATA-RATA HARGA"), &m_rataHargaLabel,
                                        QStringLiteral("statValue"), pusat));
    kartuStatistik->addWidget(buatKartu(QStringLiteral("BARANG TERMAHAL"), &m_termahalLabel,
                                        QStringLiteral("statValueSmall"), pusat));
    kartuStatistik->addWidget(buatKartu(QStringLiteral("STOK PALING SEDIKIT"), &m_stokTerendahLabel,
                                        QStringLiteral("statValueSmall"), pusat));
    utama->addLayout(kartuStatistik);

    auto *isi = new QSplitter(Qt::Horizontal, pusat);
    isi->setChildrenCollapsible(false);
    isi->setHandleWidth(10);

    auto *panelBarang = new QWidget(isi);
    auto *layoutBarang = new QVBoxLayout(panelBarang);
    layoutBarang->setContentsMargins(0, 0, 3, 0);
    layoutBarang->setSpacing(10);

    auto *barisAlat = new QHBoxLayout;
    auto *judulDaftar = buatJudul(QStringLiteral("Daftar Barang"), panelBarang);
    barisAlat->addWidget(judulDaftar);
    barisAlat->addStretch();
    m_jumlahLabel->setToolTip(QStringLiteral("Jumlah seluruh jenis barang"));
    layoutBarang->addLayout(barisAlat);

    auto *filter = new QHBoxLayout;
    m_pencarian = new QLineEdit(panelBarang);
    m_pencarian->setPlaceholderText(QStringLiteral("Cari kode, nama, atau kategori..."));
    m_pencarian->setClearButtonEnabled(true);
    m_pengurutan = new QComboBox(panelBarang);
    m_pengurutan->addItem(QStringLiteral("Urut: Nama"), static_cast<int>(KriteriaUrut::Nama));
    m_pengurutan->addItem(QStringLiteral("Urut: Harga"), static_cast<int>(KriteriaUrut::Harga));
    m_pengurutan->addItem(QStringLiteral("Urut: Stok"), static_cast<int>(KriteriaUrut::Stok));
    filter->addWidget(m_pencarian, 1);
    filter->addWidget(m_pengurutan);
    layoutBarang->addLayout(filter);

    auto *aksiBarang = new QHBoxLayout;
    auto *tambah = buatTombol(QStringLiteral("+ Tambah barang"), QStringLiteral("primaryButton"), panelBarang);
    auto *ubah = buatTombol(QStringLiteral("Ubah"), QString(), panelBarang);
    auto *hapus = buatTombol(QStringLiteral("Hapus"), QStringLiteral("dangerButton"), panelBarang);
    aksiBarang->addWidget(tambah);
    aksiBarang->addWidget(ubah);
    aksiBarang->addWidget(hapus);
    aksiBarang->addStretch();
    layoutBarang->addLayout(aksiBarang);

    auto *tab = new QTabWidget(panelBarang);
    m_tabelBarang = buatTabel({QStringLiteral("Kode"), QStringLiteral("Nama"),
                               QStringLiteral("Kategori"), QStringLiteral("Harga"),
                               QStringLiteral("Stok"), QStringLiteral("Min."),
                               QStringLiteral("Tanggal masuk")}, tab);
    m_tabelBarang->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    auto *halamanBarang = new QWidget(tab);
    auto *halamanBarangLayout = new QVBoxLayout(halamanBarang);
    halamanBarangLayout->setContentsMargins(0, 0, 0, 0);
    halamanBarangLayout->addWidget(m_tabelBarang);
    tab->addTab(halamanBarang, QStringLiteral("Barang"));
    m_tabelTransaksi = buatTabel({QStringLiteral("ID"), QStringLiteral("Kode"),
                                  QStringLiteral("Jumlah"), QStringLiteral("Total"),
                                  QStringLiteral("Tanggal")}, tab);
    auto *halamanTransaksi = new QWidget(tab);
    auto *halamanTransaksiLayout = new QVBoxLayout(halamanTransaksi);
    halamanTransaksiLayout->setContentsMargins(0, 0, 0, 0);
    halamanTransaksiLayout->addWidget(m_tabelTransaksi);
    tab->addTab(halamanTransaksi, QStringLiteral("Riwayat penjualan"));
    layoutBarang->addWidget(tab, 1);

    auto *panelKananKonten = new QWidget;
    auto *layoutKananKonten = new QVBoxLayout(panelKananKonten);
    layoutKananKonten->setContentsMargins(1, 0, 2, 0);
    layoutKananKonten->setSpacing(10);

    auto *grupForm = new QGroupBox(QStringLiteral("Tambah / Ubah Barang"), panelKananKonten);
    auto *layoutForm = new QVBoxLayout(grupForm);
    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignLeft);
    form->setFormAlignment(Qt::AlignTop);
    form->setHorizontalSpacing(10);
    form->setVerticalSpacing(9);
    m_kodeInput = new QLineEdit(grupForm);
    m_kodeInput->setMaxLength(7);
    m_kodeInput->setPlaceholderText(QStringLiteral("BRG001"));
    m_namaInput = new QLineEdit(grupForm);
    m_namaInput->setMaxLength(29);
    m_namaInput->setPlaceholderText(QStringLiteral("Nama barang"));
    m_kategoriInput = new QComboBox(grupForm);
    m_kategoriInput->setEditable(true);
    m_kategoriInput->addItems({QStringLiteral("Sembako"), QStringLiteral("Minuman"),
                               QStringLiteral("Makanan"), QStringLiteral("Kebutuhan"),
                               QStringLiteral("Rokok"), QStringLiteral("Lainnya")});
    m_kategoriInput->lineEdit()->setMaxLength(14);
    m_hargaInput = new QSpinBox(grupForm);
    m_hargaInput->setRange(0, 100000000);
    m_hargaInput->setSingleStep(500);
    m_hargaInput->setGroupSeparatorShown(true);
    m_hargaInput->setSuffix(QStringLiteral(" Rp"));
    m_stokInput = new QSpinBox(grupForm);
    m_stokInput->setRange(0, 10000);
    m_minimumInput = new QSpinBox(grupForm);
    m_minimumInput->setRange(0, 10000);
    m_tanggalInput = new QDateEdit(QDate::currentDate(), grupForm);
    m_tanggalInput->setCalendarPopup(true);
    m_tanggalInput->setDisplayFormat(QStringLiteral("dd MMM yyyy"));
    m_tanggalInput->setDateRange(QDate(2000, 1, 1), QDate(2100, 12, 31));
    form->addRow(QStringLiteral("Kode barang"), m_kodeInput);
    form->addRow(QStringLiteral("Nama"), m_namaInput);
    form->addRow(QStringLiteral("Kategori"), m_kategoriInput);
    form->addRow(QStringLiteral("Harga satuan"), m_hargaInput);
    form->addRow(QStringLiteral("Stok saat ini"), m_stokInput);
    form->addRow(QStringLiteral("Stok minimum"), m_minimumInput);
    form->addRow(QStringLiteral("Tanggal masuk"), m_tanggalInput);
    layoutForm->addLayout(form);
    auto *aksiForm = new QHBoxLayout;
    auto *simpanForm = buatTombol(QStringLiteral("Simpan barang"), QStringLiteral("primaryButton"), grupForm);
    auto *batalForm = buatTombol(QStringLiteral("Batal"), QString(), grupForm);
    aksiForm->addWidget(simpanForm);
    aksiForm->addWidget(batalForm);
    layoutForm->addLayout(aksiForm);
    layoutKananKonten->addWidget(grupForm);

    auto *grupJual = new QGroupBox(QStringLiteral("Transaksi Penjualan"), panelKananKonten);
    auto *layoutJual = new QVBoxLayout(grupJual);
    auto *formJual = new QFormLayout;
    m_barangJual = new QComboBox(grupJual);
    m_jumlahJual = new QSpinBox(grupJual);
    m_jumlahJual->setRange(1, 10000);
    m_jumlahJual->setValue(1);
    formJual->addRow(QStringLiteral("Pilih barang"), m_barangJual);
    formJual->addRow(QStringLiteral("Jumlah terjual"), m_jumlahJual);
    layoutJual->addLayout(formJual);
    m_rincianJual = new QLabel(grupJual);
    m_rincianJual->setWordWrap(true);
    m_rincianJual->setStyleSheet(QStringLiteral("color: #607167; padding: 3px 1px;"));
    layoutJual->addWidget(m_rincianJual);
    auto *jual = buatTombol(QStringLiteral("Proses penjualan"), QStringLiteral("primaryButton"), grupJual);
    layoutJual->addWidget(jual);
    layoutKananKonten->addWidget(grupJual);

    auto *grupMenipis = new QGroupBox(QStringLiteral("Perlu Restok"), panelKananKonten);
    auto *layoutMenipis = new QVBoxLayout(grupMenipis);
    auto *catatanMenipis = new QLabel(QStringLiteral("Stok sama dengan atau di bawah batas minimum."), grupMenipis);
    catatanMenipis->setObjectName(QStringLiteral("appSubtitle"));
    layoutMenipis->addWidget(catatanMenipis);
    m_tabelStokMenipis = buatTabel({QStringLiteral("Barang"), QStringLiteral("Stok"),
                                    QStringLiteral("Min.")}, grupMenipis);
    m_tabelStokMenipis->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_tabelStokMenipis->setMaximumHeight(175);
    layoutMenipis->addWidget(m_tabelStokMenipis);
    layoutKananKonten->addWidget(grupMenipis);
    layoutKananKonten->addStretch();

    auto *gulirKanan = new QScrollArea(isi);
    gulirKanan->setWidgetResizable(true);
    gulirKanan->setFrameShape(QFrame::NoFrame);
    gulirKanan->setWidget(panelKananKonten);
    isi->addWidget(panelBarang);
    isi->addWidget(gulirKanan);
    isi->setStretchFactor(0, 7);
    isi->setStretchFactor(1, 3);
    isi->setSizes({900, 400});
    utama->addWidget(isi, 1);

    m_status = new QLabel(QStringLiteral("Siap."), pusat);
    m_status->setObjectName(QStringLiteral("appSubtitle"));
    utama->addWidget(m_status);
    setCentralWidget(pusat);
    statusBar()->showMessage(QStringLiteral("Penyimpanan otomatis aktif — data tersimpan di data/"), 5000);

    connect(m_pencarian, &QLineEdit::textChanged, this, [this] { perbaruiTabelBarang(); });
    connect(m_pengurutan, &QComboBox::currentIndexChanged, this, [this] { perbaruiTabelBarang(); });
    connect(tambah, &QPushButton::clicked, this, [this] { mulaiTambah(); });
    connect(ubah, &QPushButton::clicked, this, [this] { mulaiUbah(); });
    connect(hapus, &QPushButton::clicked, this, [this] { hapusPilihan(); });
    connect(simpanForm, &QPushButton::clicked, this, [this] { simpanFormBarang(); });
    connect(batalForm, &QPushButton::clicked, this, [this] { bersihkanFormBarang(); });
    connect(m_tabelBarang, &QTableWidget::cellDoubleClicked, this,
            [this](int, int) { mulaiUbah(); });
    connect(m_barangJual, &QComboBox::currentIndexChanged, this,
            [this] { perbaruiRincianPenjualan(); });
    connect(m_jumlahJual, &QSpinBox::valueChanged, this,
            [this] { perbaruiRincianPenjualan(); });
    connect(jual, &QPushButton::clicked, this, [this] { prosesPenjualan(); });
}

void JendelaUtama::muatData()
{
    const HasilBaca hasil = Berkas::baca(m_folderData);
    m_barang = hasil.barang;
    m_transaksi = hasil.transaksi;
    perbaruiTabelBarang();
    perbaruiTabelTransaksi();
    perbaruiStatistik();
    perbaruiDaftarStokMenipis();
    perbaruiPilihanBarang();
    if (!hasil.peringatan.isEmpty()) {
        QMessageBox pesan(this);
        pesan.setIcon(QMessageBox::Warning);
        pesan.setWindowTitle(QStringLiteral("Beberapa baris data dilewati"));
        pesan.setText(QStringLiteral("%1 masalah ditemukan saat membaca data. Baris bermasalah dilewati agar aplikasi tetap dapat digunakan.")
                          .arg(hasil.peringatan.size()));
        pesan.setDetailedText(hasil.peringatan.join(QLatin1Char('\n')));
        pesan.setStandardButtons(QMessageBox::Ok);
        pesan.exec();
        tampilkanStatus(QStringLiteral("Data dimuat dengan %1 baris bermasalah yang dilewati.")
                            .arg(hasil.peringatan.size()));
    }
}

bool JendelaUtama::simpanSemua()
{
    QString pesanError;
    if (!Berkas::simpanBarang(m_folderData, m_barang, &pesanError)
        || !Berkas::simpanTransaksi(m_folderData, m_transaksi, &pesanError)) {
        QMessageBox::critical(this, QStringLiteral("Gagal menyimpan data"), pesanError);
        tampilkanStatus(QStringLiteral("Penyimpanan gagal."));
        return false;
    }
    return true;
}

void JendelaUtama::perbaruiTabelBarang()
{
    std::    vector<Barang> tampilan = cariBarang(m_barang, m_pencarian->text());
    const KriteriaUrut kriteria = static_cast<KriteriaUrut>(m_pengurutan->currentData().toInt());
    urutkanBarang(tampilan, kriteria);
    m_tabelBarang->setRowCount(static_cast<int>(tampilan.size()));
    for (int baris = 0; baris < static_cast<int>(tampilan.size()); ++baris) {
        const Barang &item = tampilan[static_cast<std::size_t>(baris)];
        const QStringList nilai{item.kode, item.nama, item.kategori, rupiah(item.harga),
                                QString::number(item.stok), QString::number(item.stokMinimum),
                                formatTanggal(item.tanggalMasuk)};
        for (int kolom = 0; kolom < nilai.size(); ++kolom) {
            auto *sel = new QTableWidgetItem(nilai.at(kolom));
            if (kolom == 0) {
                sel->setData(Qt::UserRole, item.kode);
            }
            if (kolom == 3 || kolom == 4 || kolom == 5) {
                sel->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            }
            m_tabelBarang->setItem(baris, kolom, sel);
        }
    }
}

void JendelaUtama::perbaruiTabelTransaksi()
{
    m_tabelTransaksi->setRowCount(static_cast<int>(m_transaksi.size()));
    for (int baris = 0; baris < static_cast<int>(m_transaksi.size()); ++baris) {
        const Transaksi &item = m_transaksi[static_cast<std::size_t>(baris)];
        const QStringList nilai{item.id, item.kodeBarang, QString::number(item.jumlah),
                                rupiah(item.totalHarga), formatTanggal(item.tanggal)};
        for (int kolom = 0; kolom < nilai.size(); ++kolom) {
            m_tabelTransaksi->setItem(baris, kolom, new QTableWidgetItem(nilai.at(kolom)));
        }
    }
    m_tabelTransaksi->scrollToBottom();
}

void JendelaUtama::perbaruiStatistik()
{
    m_jumlahLabel->setText(QString::number(m_barang.size()));
    m_totalStokLabel->setText(rupiah(hitungTotalNilaiStok(m_barang)));
    m_rataHargaLabel->setText(rupiahRata(hitungRataRataHarga(m_barang)));
    if (m_barang.empty()) {
        m_termahalLabel->setText(QStringLiteral("Belum ada barang"));
        m_stokTerendahLabel->setText(QStringLiteral("Belum ada barang"));
        return;
    }
    const auto termahal = max_element(m_barang.begin(), m_barang.end(),
        [](const Barang &a, const Barang &b) { return a.harga < b.harga; });
    const auto stokTerendah = min_element(m_barang.begin(), m_barang.end(),
        [](const Barang &a, const Barang &b) { return a.stok < b.stok; });
    m_termahalLabel->setText(QStringLiteral("%1 · %2")
                                 .arg(termahal->nama, rupiah(termahal->harga)));
    m_stokTerendahLabel->setText(QStringLiteral("%1 · %2 unit")
                                     .arg(stokTerendah->nama)
                                     .arg(stokTerendah->stok));
}

void JendelaUtama::perbaruiDaftarStokMenipis()
{
    const vector<Barang> menipis = cariStokMenipis(m_barang);
    m_tabelStokMenipis->setRowCount(static_cast<int>(menipis.size()));
    for (int baris = 0; baris < static_cast<int>(menipis.size()); ++baris) {
        const Barang &item = menipis[static_cast<std::size_t>(baris)];
        m_tabelStokMenipis->setItem(baris, 0, new QTableWidgetItem(item.nama));
        m_tabelStokMenipis->setItem(baris, 1, new QTableWidgetItem(QString::number(item.stok)));
        m_tabelStokMenipis->setItem(baris, 2, new QTableWidgetItem(QString::number(item.stokMinimum)));
    }
}

void JendelaUtama::perbaruiPilihanBarang()
{
    const QString kodeLama = m_barangJual->currentData().toString();
    m_barangJual->clear();
    for (const Barang &item : m_barang) {
        m_barangJual->addItem(QStringLiteral("%1 · %2").arg(item.kode, item.nama), item.kode);
    }
    const int indeksLama = m_barangJual->findData(kodeLama);
    if (indeksLama >= 0) {
        m_barangJual->setCurrentIndex(indeksLama);
    }
    perbaruiRincianPenjualan();
}

void JendelaUtama::mulaiTambah()
{
    bersihkanFormBarang();
    m_kodeInput->setFocus();
}

void JendelaUtama::mulaiUbah()
{
    const QString kode = kodeTerpilih();
    const int indeks = cariDenganKode(m_barang, kode);
    if (indeks < 0) {
        QMessageBox::information(this, QStringLiteral("Pilih barang"),
                                 QStringLiteral("Pilih satu baris barang yang akan diubah."));
        return;
    }
    const Barang &item = m_barang[static_cast<std::size_t>(indeks)];
    m_kodeSedangDiedit = item.kode;
    m_kodeInput->setText(item.kode);
    m_namaInput->setText(item.nama);
    m_kategoriInput->setCurrentText(item.kategori);
    m_hargaInput->setValue(item.harga);
    m_stokInput->setValue(item.stok);
    m_minimumInput->setValue(item.stokMinimum);
    m_tanggalInput->setDate(QDate(item.tanggalMasuk.tahun,
                                  item.tanggalMasuk.bulan,
                                  item.tanggalMasuk.hari));
    m_kodeInput->setFocus();
    tampilkanStatus(QStringLiteral("Mengubah data %1.").arg(item.kode));
}

void JendelaUtama::hapusPilihan()
{
    const QString kode = kodeTerpilih();
    const int indeks = cariDenganKode(m_barang, kode);
    if (indeks < 0) {
        QMessageBox::information(this, QStringLiteral("Pilih barang"),
                                 QStringLiteral("Pilih satu baris barang yang akan dihapus."));
        return;
    }
    const Barang item = m_barang[static_cast<std::size_t>(indeks)];
    const auto pilihan = QMessageBox::question(
        this, QStringLiteral("Konfirmasi hapus"),
        QStringLiteral("Hapus %1 (%2) dari daftar barang? Riwayat penjualan tetap disimpan.")
            .arg(item.nama, item.kode),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (pilihan != QMessageBox::Yes) {
        return;
    }
    m_barang.erase(m_barang.begin() + indeks);
    if (m_kodeSedangDiedit.compare(item.kode, Qt::CaseInsensitive) == 0) {
        bersihkanFormBarang();
    }
    perbaruiTabelBarang();
    perbaruiStatistik();
    perbaruiDaftarStokMenipis();
    perbaruiPilihanBarang();
    if (simpanSemua()) {
        tampilkanStatus(QStringLiteral("%1 berhasil dihapus.").arg(item.nama));
    }
}

void JendelaUtama::simpanFormBarang()
{
    const QDate tanggal = m_tanggalInput->date();
    Barang item{m_kodeInput->text().trimmed().toUpper(), m_namaInput->text().trimmed(),
                m_kategoriInput->currentText().trimmed(), m_hargaInput->value(),
                m_stokInput->value(), m_minimumInput->value(),
                {tanggal.day(), tanggal.month(), tanggal.year()}};
    const QString alasan = validasiBarang(item);
    if (!alasan.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("Input belum valid"), alasan);
        return;
    }
    const int indeksKode = cariDenganKode(m_barang, item.kode);
    const bool sedangEdit = !m_kodeSedangDiedit.isEmpty();
    if (sedangEdit) {
        const int indeksLama = cariDenganKode(m_barang, m_kodeSedangDiedit);
        if (indeksLama < 0) {
            QMessageBox::warning(this, QStringLiteral("Data berubah"),
                                 QStringLiteral("Barang yang sedang diubah tidak lagi tersedia."));
            bersihkanFormBarang();
            return;
        }
        if (indeksKode >= 0
            && m_barang[static_cast<std::size_t>(indeksKode)].kode.compare(
                   m_kodeSedangDiedit, Qt::CaseInsensitive) != 0) {
            QMessageBox::warning(this, QStringLiteral("Kode duplikat"),
                                 QStringLiteral("Kode barang tersebut sudah digunakan."));
            return;
        }
        if (namaSudahDipakai(m_barang, item.nama, m_kodeSedangDiedit)) {
            QMessageBox::warning(this, QStringLiteral("Nama duplikat"),
                                 QStringLiteral("Nama barang tersebut sudah digunakan."));
            return;
        }
        m_barang[static_cast<std::size_t>(indeksLama)] = item;
    } else {
        if (indeksKode >= 0) {
            QMessageBox::warning(this, QStringLiteral("Kode duplikat"),
                                 QStringLiteral("Kode barang tersebut sudah digunakan."));
            return;
        }
        if (namaSudahDipakai(m_barang, item.nama)) {
            QMessageBox::warning(this, QStringLiteral("Nama duplikat"),
                                 QStringLiteral("Nama barang tersebut sudah digunakan."));
            return;
        }
        m_barang.push_back(item);
    }
    perbaruiTabelBarang();
    perbaruiStatistik();
    perbaruiDaftarStokMenipis();
    perbaruiPilihanBarang();
    if (simpanSemua()) {
        tampilkanStatus(QStringLiteral("%1 berhasil %2 dan disimpan.")
                            .arg(item.nama, sedangEdit ? QStringLiteral("diperbarui")
                                                       : QStringLiteral("ditambahkan")));
        bersihkanFormBarang();
    }
}

void JendelaUtama::bersihkanFormBarang()
{
    m_kodeSedangDiedit.clear();
    m_kodeInput->clear();
    m_namaInput->clear();
    m_kategoriInput->setCurrentIndex(-1);
    m_kategoriInput->setEditText(QString());
    m_hargaInput->setValue(0);
    m_stokInput->setValue(0);
    m_minimumInput->setValue(0);
    m_tanggalInput->setDate(QDate::currentDate());
    tampilkanStatus(QStringLiteral("Form barang siap digunakan."));
}

void JendelaUtama::perbaruiRincianPenjualan()
{
    const int indeks = cariDenganKode(m_barang, m_barangJual->currentData().toString());
    if (indeks < 0) {
        m_rincianJual->setText(QStringLiteral("Tambahkan barang terlebih dahulu untuk mencatat penjualan."));
        m_jumlahJual->setEnabled(false);
        return;
    }
    const Barang &item = m_barang[static_cast<std::size_t>(indeks)];
    m_jumlahJual->setEnabled(item.stok > 0);
    m_jumlahJual->setMaximum(max(1, item.stok));
    const qint64 total = static_cast<qint64>(item.harga) * m_jumlahJual->value();
    m_rincianJual->setText(QStringLiteral("Harga %1 · Stok tersedia %2\nTotal penjualan %3")
                               .arg(rupiah(item.harga))
                               .arg(item.stok)
                               .arg(rupiah(total)));
}

void JendelaUtama::prosesPenjualan()
{
    const int indeks = cariDenganKode(m_barang, m_barangJual->currentData().toString());
    if (indeks < 0) {
        QMessageBox::warning(this, QStringLiteral("Barang tidak tersedia"),
                             QStringLiteral("Pilih barang yang tersedia untuk dijual."));
        return;
    }
    Barang &item = m_barang[static_cast<std::size_t>(indeks)];
    const int jumlah = m_jumlahJual->value();
    if (jumlah <= 0 || jumlah > item.stok) {
        QMessageBox::warning(this, QStringLiteral("Stok tidak cukup"),
                             QStringLiteral("Jumlah penjualan melebihi stok yang tersedia."));
        return;
    }

    int nomorBerikutnya = 1;
    for (const Transaksi &transaksi : m_transaksi) {
        const QString angkaId = transaksi.id.mid(3);
        bool ok = false;
        const int nomor = angkaId.toInt(&ok);
        if (ok) {
            nomorBerikutnya = max(nomorBerikutnya, nomor + 1);
        }
    }
    const QDate hariIni = QDate::currentDate();
    const Transaksi transaksi{
        QStringLiteral("TRX%1").arg(nomorBerikutnya, 3, 10, QLatin1Char('0')),
        item.kode, jumlah, static_cast<qint64>(item.harga) * jumlah,
        {hariIni.day(), hariIni.month(), hariIni.year()}};
    item.stok -= jumlah;
    m_transaksi.push_back(transaksi);
    perbaruiTabelBarang();
    perbaruiTabelTransaksi();
    perbaruiStatistik();
    perbaruiDaftarStokMenipis();
    perbaruiRincianPenjualan();
    if (simpanSemua()) {
        tampilkanStatus(QStringLiteral("Penjualan %1 tercatat · total %2 · ID %3.")
                            .arg(item.nama, rupiah(transaksi.totalHarga), transaksi.id));
        QMessageBox::information(this, QStringLiteral("Penjualan berhasil"),
                                 QStringLiteral("%1 unit %2 terjual.\nTotal: %3\nID transaksi: %4")
                                     .arg(jumlah)
                                     .arg(item.nama, rupiah(transaksi.totalHarga), transaksi.id));
    }
}

void JendelaUtama::tampilkanStatus(const QString &pesan)
{
    m_status->setText(pesan);
    statusBar()->showMessage(pesan, 6000);
}

QString JendelaUtama::kodeTerpilih() const
{
    const int baris = m_tabelBarang->currentRow();
    if (baris < 0 || !m_tabelBarang->item(baris, 0)) {
        return {};
    }
    return m_tabelBarang->item(baris, 0)->data(Qt::UserRole).toString();
}

void JendelaUtama::closeEvent(QCloseEvent *event)
{
    QMessageBox pesan(this);
    pesan.setIcon(QMessageBox::Question);
    pesan.setWindowTitle(QStringLiteral("Simpan sebelum keluar?"));
    pesan.setText(QStringLiteral("Apakah Anda ingin menyimpan data sebelum menutup aplikasi?"));
    auto *tombolSimpan = pesan.addButton(QStringLiteral("Simpan dan keluar"), QMessageBox::AcceptRole);
    auto *tombolTanpaSimpan = pesan.addButton(QStringLiteral("Keluar"), QMessageBox::DestructiveRole);
    auto *tombolBatal = pesan.addButton(QStringLiteral("Batal"), QMessageBox::RejectRole);
    pesan.setDefaultButton(qobject_cast<QPushButton *>(tombolSimpan));
    pesan.exec();
    if (pesan.clickedButton() == tombolSimpan) {
        if (simpanSemua()) {
            event->accept();
        } else {
            event->ignore();
        }
    } else if (pesan.clickedButton() == tombolTanpaSimpan) {
        event->accept();
    } else {
        Q_UNUSED(tombolBatal)
        event->ignore();
    }
}
