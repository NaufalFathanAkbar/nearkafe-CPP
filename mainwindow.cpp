#include "mainwindow.h"
#include "menu.h"
#include "itempesanan.h"
#include "pembayaran.h"
#include "menupromo.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QTextEdit>
#include <QDialog>
#include <QLocale>
#include <QFont>
#include <QScrollArea>
#include <QEvent>
#include <QMouseEvent>

#include <QChartView>
#include <QChart>
#include <QBarSeries>
#include <QBarSet>
#include <QBarCategoryAxis>
#include <QValueAxis>


// ===== Tema warna NearKafe (dark mode) =====
static const QString BG       = "#0E0E0E";
static const QString SURFACE  = "#1C1B1B";
static const QString CARD     = "#2A2929";
static const QString PRIMARY  = "#C8831A";
static const QString PRIM_LT  = "#E8A84A";
static const QString TEXT     = "#FFFFFF";
static const QString TEXT2    = "#B0B0B0";
static const QString BUKA     = "#4CAF50";
static const QString HAMPIR   = "#FF9800";
static const QString TUTUP    = "#F44336";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // ---- Siapkan akun kasir = 3 anggota kelompok (branding) ----
    daftarKasir.append(Kasir(1, "Naufal Fathan Akbar", "24081010222", "1234"));
    daftarKasir.append(Kasir(2, "Nur Azizah Dwi Kartini Putri", "24081010161", "1234"));
    daftarKasir.append(Kasir(3, "Agnesia Betania Saragih", "24081010020", "1234"));

    // ---- Siapkan kafe + menu ----
    kafe = new Kafe("NearKafe Corner", "Rungkut, Surabaya", "Buka");
    kafe->tambahMenu(new Menu(1, "Kopi Susu",      "Kopi",     18000, 50));
    kafe->tambahMenu(new Menu(2, "Americano",      "Kopi",     15000, 50));
    kafe->tambahMenu(new Menu(3, "Cappuccino",     "Kopi",     22000, 40));
    kafe->tambahMenu(new Menu(4, "Matcha Latte",   "Non-Kopi", 25000, 30));
    kafe->tambahMenu(new Menu(5, "Coklat Panas",   "Non-Kopi", 20000, 30));
    kafe->tambahMenu(new Menu(6, "Teh Tarik",      "Non-Kopi", 12000, 60));
    kafe->tambahMenu(new Menu(7, "Roti Bakar",     "Makanan",  15000, 25));
    kafe->tambahMenu(new Menu(8, "Kentang Goreng", "Makanan",  17000, 25));
    // MenuPromo = objek turunan (inheritance). Disimpan sebagai Menu* (polymorphism).
    kafe->tambahMenu(new MenuPromo(9, "Kopi Spesial Promo", "Kopi", 24000, 20, 0.25));
    kafe->tambahMenu(new MenuPromo(10, "Paket Hemat Sore",  "Makanan", 30000, 15, 0.20));

    setWindowTitle("NearKafe POS - Find Space, Create Opportunity");
    resize(980, 660);
    setStyleSheet("QMainWindow { background:" + BG + "; }");

    stack = new QStackedWidget(this);
    setCentralWidget(stack);

    buatHalamanLogin();
    buatHalamanPOS();
    stack->addWidget(halamanLogin);   // index 0
    stack->addWidget(halamanPOS);     // index 1
    stack->setCurrentIndex(0);
}

MainWindow::~MainWindow()
{
    delete kafe;
    if (pesananAktif) delete pesananAktif;
}

// Format angka menjadi "Rp 18.000"
QString MainWindow::rupiah(double nilai) const
{
    QLocale loc(QLocale::Indonesian);
    QString angka = loc.toString(nilai, 'f', 0);
    return angka;
}

// ============================================================
//  HALAMAN LOGIN
// ============================================================
void MainWindow::buatHalamanLogin()
{
    halamanLogin = new QWidget;
    halamanLogin->setStyleSheet("background:" + BG + ";");

    QVBoxLayout *luar = new QVBoxLayout(halamanLogin);
    luar->setAlignment(Qt::AlignCenter);

    QWidget *card = new QWidget;
    card->setFixedWidth(440);
    card->setStyleSheet("background:" + CARD + "; border-radius:12px;");
    QVBoxLayout *v = new QVBoxLayout(card);
    v->setContentsMargins(48, 36, 48, 36);
    v->setSpacing(8);

    // Logo (easter egg: klik -> Tentang Kami)
    QPushButton *logo = new QPushButton("NearKafe");
    logo->setCursor(Qt::PointingHandCursor);
    logo->setToolTip("Psst... coba klik aku beberapa kali");
    logo->setStyleSheet("QPushButton { color:" + PRIMARY +
        "; font-size:34px; font-weight:bold; border:none; background:transparent; }");
    connect(logo, &QPushButton::clicked, this, &MainWindow::easterEggLogo);

    QLabel *tag = new QLabel("Find Space, Create Opportunity");
    tag->setAlignment(Qt::AlignCenter);
    tag->setStyleSheet("color:" + TEXT2 + "; font-style:italic; font-size:13px;");

    QLabel *judul = new QLabel("Login Kasir");
    judul->setAlignment(Qt::AlignCenter);
    judul->setStyleSheet("color:" + TEXT + "; font-size:16px; font-weight:bold;");

    QLabel *labKasir = new QLabel("Pilih akun kasir:");
    labKasir->setStyleSheet("color:" + TEXT2 + "; font-size:12px;");

    comboKasir = new QComboBox;
    for (const Kasir &k : daftarKasir) {
        comboKasir->addItem(k.getNama() + "  (" + k.getNpm() + ")");
    }
    comboKasir->setStyleSheet(
        "QComboBox { background:" + SURFACE + "; color:" + TEXT +
        "; padding:8px; border:1px solid #3A3A39; border-radius:6px; }");

    QLabel *labPass = new QLabel("Password:");
    labPass->setStyleSheet("color:" + TEXT2 + "; font-size:12px;");

    editPassword = new QLineEdit;
    editPassword->setEchoMode(QLineEdit::Password);
    editPassword->setStyleSheet(
        "QLineEdit { background:" + SURFACE + "; color:" + TEXT +
        "; padding:8px; border:1px solid #3A3A39; border-radius:6px; }");
    connect(editPassword, &QLineEdit::returnPressed, this, &MainWindow::cobaLogin);

    QPushButton *btn = new QPushButton("Masuk");
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(
        "QPushButton { background:" + PRIMARY + "; color:#1C1B1B; font-weight:bold;"
        " font-size:14px; padding:10px; border:none; border-radius:6px; }"
        "QPushButton:hover { background:" + PRIM_LT + "; }");
    connect(btn, &QPushButton::clicked, this, &MainWindow::cobaLogin);

    QLabel *hint = new QLabel("Password default semua kasir: 1234");
    hint->setAlignment(Qt::AlignCenter);
    hint->setStyleSheet("color:" + TEXT2 + "; font-size:11px;");

    v->addWidget(logo);
    v->addWidget(tag);
    v->addSpacing(20);
    v->addWidget(judul);
    v->addSpacing(14);
    v->addWidget(labKasir);
    v->addWidget(comboKasir);
    v->addSpacing(8);
    v->addWidget(labPass);
    v->addWidget(editPassword);
    v->addSpacing(18);
    v->addWidget(btn);
    v->addSpacing(12);
    v->addWidget(hint);

    luar->addWidget(card);
}

void MainWindow::cobaLogin()
{
    Kasir dipilih = daftarKasir[comboKasir->currentIndex()];
    if (dipilih.login(editPassword->text())) {
        if (kasirLogin) delete kasirLogin;
        kasirLogin = new Kasir(dipilih);
        mulaiPesananBaru();
        lblKasir->setText("Kasir: " + kasirLogin->getNama());
        refreshPesanan();
        stack->setCurrentIndex(1);
    } else {
        QMessageBox::critical(this, "Login Gagal",
            "Password salah. (default: 1234)");
    }
    editPassword->clear();
}

void MainWindow::easterEggLogo()
{
    logoKlik++;
    if (logoKlik >= 5) {
        logoKlik = 0;
        QMessageBox::information(this, "Tentang Kami",
            "NearKafe POS - Owner Panel\n\n"
            "Dibuat dengan kopi (dan sedikit panik) oleh:\n"
            "  - Naufal Fathan Akbar  (24081010222)\n"
            "  - Nur Azizah Dwi Kartini Putri  (24081010161)\n"
            "  - Agnesia Betania Saragih  (24081010020)\n\n"
            "Program Studi Informatika - UPNVJT 2026\n"
            "\"Find Space, Create Opportunity\"\n\n"
            "(Selamat, kamu menemukan easter egg!)");
    }
}

// ============================================================
//  HALAMAN POS
// ============================================================
void MainWindow::buatHalamanPOS()
{
    halamanPOS = new QWidget;
    halamanPOS->setStyleSheet("background:" + BG + ";");
    QVBoxLayout *vRoot = new QVBoxLayout(halamanPOS);
    vRoot->setContentsMargins(0, 0, 0, 0);
    vRoot->setSpacing(0);

    // ---- Bar atas ----
    QWidget *top = new QWidget;
    top->setStyleSheet("background:" + SURFACE + ";");
    QHBoxLayout *hTop = new QHBoxLayout(top);
    hTop->setContentsMargins(16, 10, 16, 10);

    QLabel *brand = new QLabel("NearKafe");
    brand->setStyleSheet("color:" + PRIMARY + "; font-size:20px; font-weight:bold;");
    QLabel *sub = new QLabel("POS Owner Panel");
    sub->setStyleSheet("color:" + TEXT2 + "; font-size:12px;");

    lblStatusKafe = new QLabel("Buka");
    lblStatusKafe->setCursor(Qt::PointingHandCursor);
    lblStatusKafe->setToolTip("Klik untuk ganti status kafe");
    lblStatusKafe->setStyleSheet("color:" + BUKA + "; font-size:13px; font-weight:bold;");
    // QLabel tidak punya sinyal klik, jadi kita pakai event filter sederhana:
    lblStatusKafe->installEventFilter(this);

    lblKasir = new QLabel("Kasir: -");
    lblKasir->setStyleSheet("color:" + TEXT + "; font-size:13px;");

    QPushButton *btnLogout = new QPushButton("Logout");
    btnLogout->setCursor(Qt::PointingHandCursor);
    btnLogout->setStyleSheet(
        "QPushButton { background:" + CARD + "; color:" + PRIM_LT +
        "; font-weight:bold; font-size:12px; padding:8px 14px; border:none; border-radius:6px; }");
    connect(btnLogout, &QPushButton::clicked, this, &MainWindow::logout);

    hTop->addWidget(brand);
    hTop->addWidget(sub);
    hTop->addStretch();
    hTop->addWidget(lblStatusKafe);
    hTop->addSpacing(10);
    hTop->addWidget(lblKasir);
    hTop->addSpacing(10);
    hTop->addWidget(btnLogout);

    vRoot->addWidget(top);

    // ---- Badan: kiri (menu) + kanan (pesanan) ----
    QHBoxLayout *hBadan = new QHBoxLayout;
    hBadan->setContentsMargins(12, 12, 12, 12);
    hBadan->setSpacing(12);

    // Kiri: grid menu
    QWidget *kiri = new QWidget;
    QVBoxLayout *vKiri = new QVBoxLayout(kiri);
    vKiri->setContentsMargins(0, 0, 0, 0);
    QLabel *hMenu = new QLabel("Menu  -  klik untuk menambah ke pesanan");
    hMenu->setStyleSheet("color:" + TEXT2 + "; font-size:13px;");
    vKiri->addWidget(hMenu);

    QWidget *gridW = new QWidget;
    QGridLayout *grid = new QGridLayout(gridW);
    grid->setSpacing(10);
    QVector<Menu*> &menus = kafe->getDaftarMenu();
    for (int i = 0; i < menus.size(); i++) {
        Menu *m = menus[i];
        QString teksTombol;
        // dynamic_cast untuk cek apakah objek ini MenuPromo (polymorphism)
        MenuPromo *mp = dynamic_cast<MenuPromo*>(m);
        if (mp != nullptr) {
            int persen = (int) qRound(mp->getPersenDiskon() * 100);
            teksTombol = mp->getNama() + " [PROMO -" + QString::number(persen) + "%]\n"
                       + "Rp " + rupiah(mp->getHargaAsli())
                       + "  ->  Rp " + rupiah(mp->getHarga());
        } else {
            teksTombol = m->getNama() + "\nRp " + rupiah(m->getHarga());
        }
        QPushButton *b = new QPushButton(teksTombol);
        b->setCursor(Qt::PointingHandCursor);
        b->setMinimumHeight(70);
        b->setStyleSheet(
            "QPushButton { background:" + CARD + "; color:" + TEXT +
            "; font-size:13px; border:none; border-radius:8px; padding:8px; }"
            "QPushButton:hover { background:#3A3A39; }");
        connect(b, &QPushButton::clicked, this, [this, i]() { tambahKeMenu(i); });
        grid->addWidget(b, i / 2, i % 2);
    }
    QScrollArea *scroll = new QScrollArea;
    scroll->setWidget(gridW);
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("QScrollArea { border:none; background:" + BG + "; }");
    vKiri->addWidget(scroll);

    // Kanan: panel pesanan
    QWidget *kanan = new QWidget;
    kanan->setFixedWidth(380);
    kanan->setStyleSheet("background:" + SURFACE + "; border-radius:8px;");
    QVBoxLayout *vKanan = new QVBoxLayout(kanan);
    vKanan->setContentsMargins(12, 12, 12, 12);
    vKanan->setSpacing(8);

    QLabel *hPesanan = new QLabel("Pesanan Saat Ini");
    hPesanan->setStyleSheet("color:" + TEXT + "; font-size:15px; font-weight:bold;");
    vKanan->addWidget(hPesanan);

    tabelPesanan = new QTableWidget(0, 3);
    QStringList header; header << "Menu" << "Qty" << "Subtotal";
    tabelPesanan->setHorizontalHeaderLabels(header);
    tabelPesanan->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    tabelPesanan->verticalHeader()->setVisible(false);
    tabelPesanan->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelPesanan->setStyleSheet(
        "QTableWidget { background:" + CARD + "; color:" + TEXT +
        "; gridline-color:#3A3A39; border:1px solid #3A3A39; }"
        "QHeaderView::section { background:" + CARD + "; color:" + PRIM_LT +
        "; font-weight:bold; border:none; padding:4px; }");
    vKanan->addWidget(tabelPesanan);

    // Baris promo (easter egg)
    QHBoxLayout *hPromo = new QHBoxLayout;
    QLabel *labKode = new QLabel("Kode:");
    labKode->setStyleSheet("color:" + TEXT2 + "; font-size:13px;");
    editPromo = new QLineEdit;
    editPromo->setToolTip("Coba ketik kode promo... atau NPM seseorang ;)");
    editPromo->setStyleSheet(
        "QLineEdit { background:" + CARD + "; color:" + TEXT +
        "; padding:8px; border:1px solid #3A3A39; border-radius:6px; }");
    QPushButton *btnPromo = new QPushButton("Promo");
    btnPromo->setCursor(Qt::PointingHandCursor);
    btnPromo->setStyleSheet(
        "QPushButton { background:" + CARD + "; color:" + PRIM_LT +
        "; font-weight:bold; font-size:12px; padding:8px 14px; border:none; border-radius:6px; }");
    connect(btnPromo, &QPushButton::clicked, this, &MainWindow::terapkanPromo);
    hPromo->addWidget(labKode);
    hPromo->addWidget(editPromo);
    hPromo->addWidget(btnPromo);
    vKanan->addLayout(hPromo);

    lblSubtotal = new QLabel("Subtotal: Rp 0");
    lblSubtotal->setStyleSheet("color:" + TEXT2 + "; font-size:13px;");
    lblDiskon = new QLabel(" ");
    lblDiskon->setStyleSheet("color:" + PRIM_LT + "; font-size:13px;");
    lblTotal = new QLabel("TOTAL: Rp 0");
    lblTotal->setStyleSheet("color:" + TEXT + "; font-size:19px; font-weight:bold;");
    vKanan->addWidget(lblSubtotal);
    vKanan->addWidget(lblDiskon);
    vKanan->addWidget(lblTotal);

    // Baris bayar
    QHBoxLayout *hBayar = new QHBoxLayout;
    QLabel *labBayar = new QLabel("Bayar:");
    labBayar->setStyleSheet("color:" + TEXT2 + "; font-size:13px;");
    editBayar = new QLineEdit;
    editBayar->setToolTip("Masukkan jumlah uang yang dibayar");
    editBayar->setStyleSheet(
        "QLineEdit { background:" + CARD + "; color:" + TEXT +
        "; padding:8px; border:1px solid #3A3A39; border-radius:6px; }");
    hBayar->addWidget(labBayar);
    hBayar->addWidget(editBayar);
    vKanan->addLayout(hBayar);

    QPushButton *btnBayar = new QPushButton("Bayar & Cetak Struk");
    btnBayar->setCursor(Qt::PointingHandCursor);
    btnBayar->setStyleSheet(
        "QPushButton { background:" + PRIMARY + "; color:#1C1B1B; font-weight:bold;"
        " font-size:14px; padding:10px; border:none; border-radius:6px; }"
        "QPushButton:hover { background:" + PRIM_LT + "; }");
    connect(btnBayar, &QPushButton::clicked, this, &MainWindow::prosesBayar);
    vKanan->addWidget(btnBayar);

    // Baris aksi (grafik + batal)
    QHBoxLayout *hAksi = new QHBoxLayout;
    QPushButton *btnGrafik = new QPushButton("Grafik Penjualan");
    QPushButton *btnReset = new QPushButton("Batalkan Pesanan");
    for (QPushButton *b : {btnGrafik, btnReset}) {
        b->setCursor(Qt::PointingHandCursor);
        b->setStyleSheet(
            "QPushButton { background:" + CARD + "; color:" + PRIM_LT +
            "; font-weight:bold; font-size:12px; padding:8px; border:none; border-radius:6px; }");
    }
    connect(btnGrafik, &QPushButton::clicked, this, &MainWindow::tampilGrafik);
    connect(btnReset, &QPushButton::clicked, this, &MainWindow::batalkanPesanan);
    hAksi->addWidget(btnGrafik);
    hAksi->addWidget(btnReset);
    vKanan->addLayout(hAksi);

    hBadan->addWidget(kiri, 1);
    hBadan->addWidget(kanan);
    vRoot->addLayout(hBadan);

    updateStatusLabel();
}

// ============================================================
//  LOGIKA / AKSI
// ============================================================
void MainWindow::mulaiPesananBaru()
{
    if (pesananAktif) delete pesananAktif;
    pesananAktif = new Pesanan(idPesananBerikut++, *kasirLogin);
}

void MainWindow::tambahKeMenu(int indexMenu)
{
    Menu *m = kafe->getDaftarMenu()[indexMenu];
    pesananAktif->tambahItem(m);   // memakai overload tambahItem(Menu*)
    refreshPesanan();
}

void MainWindow::refreshPesanan()
{
    tabelPesanan->setRowCount(0);
    QVector<ItemPesanan> items = pesananAktif->getDaftarItem();
    for (const ItemPesanan &it : items) {
        int row = tabelPesanan->rowCount();
        tabelPesanan->insertRow(row);
        tabelPesanan->setItem(row, 0, new QTableWidgetItem(it.getMenu()->getNama()));
        tabelPesanan->setItem(row, 1, new QTableWidgetItem(QString::number(it.getJumlah())));
        tabelPesanan->setItem(row, 2, new QTableWidgetItem("Rp " + rupiah(it.getSubtotal())));
    }
    lblSubtotal->setText("Subtotal: Rp " + rupiah(pesananAktif->hitungSubtotal()));
    if (pesananAktif->getDiskon() > 0) {
        lblDiskon->setText("Diskon: - Rp " + rupiah(pesananAktif->getDiskon()));
    } else {
        lblDiskon->setText(" ");
    }
    lblTotal->setText("TOTAL: Rp " + rupiah(pesananAktif->hitungTotal()));
}

// Easter egg: NPM anggota -> diskon 50%, "RUNGKUT" -> diskon 30%.
void MainWindow::terapkanPromo()
{
    QString kode = editPromo->text().trimmed();

    for (const Kasir &k : daftarKasir) {
        if (k.getNpm() == kode) {
            pesananAktif->setDiskon(pesananAktif->hitungSubtotal() * 0.5);
            refreshPesanan();
            QMessageBox::information(this, "Easter Egg ditemukan!",
                "Wah, ini NPM tim developer NearKafe!\n" + k.getNama() + "\n\n"
                "Diskon spesial 50% diaktifkan.\n"
                "Terima kasih sudah ngoding sampai subuh :)");
            return;
        }
    }

    if (kode.compare("RUNGKUT", Qt::CaseInsensitive) == 0) {
        pesananAktif->setDiskon(pesananAktif->hitungSubtotal() * 0.3);
        refreshPesanan();
        QMessageBox::information(this, "Promo Rungkut",
            "Kode warga Rungkut terdeteksi!\n"
            "Diskon 30% untuk mahasiswa UPNVJT.");
        return;
    }

    QMessageBox::warning(this, "Promo", "Kode promo tidak dikenal.");
}

void MainWindow::prosesBayar()
{
    if (pesananAktif->kosong()) {
        QMessageBox::warning(this, "Info", "Pesanan masih kosong.");
        return;
    }

    bool ok;
    QString teks = editBayar->text().trimmed().replace(".", "").replace(",", "");
    double bayar = teks.toDouble(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Info", "Masukkan jumlah bayar yang valid.");
        return;
    }

    Pembayaran p(*pesananAktif, bayar, "Tunai");
    if (!p.cukup()) {
        QMessageBox::critical(this, "Info",
            "Uang bayar kurang.\nTotal: Rp " + rupiah(pesananAktif->hitungTotal()));
        return;
    }

    // Kurangi stok tiap menu yang terjual
    QVector<ItemPesanan> items = pesananAktif->getDaftarItem();
    QVector<Menu*> &menus = kafe->getDaftarMenu();
    for (const ItemPesanan &it : items) {
        for (int i = 0; i < menus.size(); i++) {
            if (menus[i]->getId() == it.getMenu()->getId()) {
                menus[i]->kurangiStok(it.getJumlah());
            }
        }
    }

    laporan.tambahPesanan(*pesananAktif);

    // ---- Susun struk ----
    QString s;
    s += "         N E A R K A F E\n";
    s += "   Find Space, Create Opportunity\n";
    s += "       " + kafe->getAlamat() + "\n";
    s += "--------------------------------\n";
    s += "No. Pesanan : " + QString::number(p.getPesanan().getIdPesanan()) + "\n";
    s += "Kasir       : " + p.getPesanan().getKasir().getNama() + "\n";
    s += "--------------------------------\n";
    for (const ItemPesanan &it : p.getPesanan().getDaftarItem()) {
        s += QString("%1 x%2\n").arg(it.getMenu()->getNama(), -18).arg(it.getJumlah());
        s += QString("%1\n").arg("Rp " + rupiah(it.getSubtotal()), 24);
    }
    s += "--------------------------------\n";
    s += "Subtotal    : Rp " + rupiah(p.getPesanan().hitungSubtotal()) + "\n";
    if (p.getPesanan().getDiskon() > 0) {
        s += "Diskon      : Rp " + rupiah(p.getPesanan().getDiskon()) + "\n";
    }
    s += "TOTAL       : Rp " + rupiah(p.getPesanan().hitungTotal()) + "\n";
    s += "Bayar       : Rp " + rupiah(p.getJumlahBayar()) + "\n";
    s += "Kembalian   : Rp " + rupiah(p.getKembalian()) + "\n";
    s += "--------------------------------\n";
    s += "   Terima kasih, sampai jumpa!\n";
    s += "  Powered by NearKafe - Kelompok\n";
    s += "  Naufal, Nur Azizah & Agnesia\n";
    s += "         UPNVJT 2026\n";

    QDialog dlg(this);
    dlg.setWindowTitle("Struk Pembayaran");
    QVBoxLayout *lay = new QVBoxLayout(&dlg);
    QTextEdit *te = new QTextEdit;
    te->setReadOnly(true);
    te->setFont(QFont("Monospace", 10));
    te->setStyleSheet("background:white; color:black;");
    te->setText(s);
    te->setMinimumSize(360, 420);
    lay->addWidget(te);
    dlg.exec();

    mulaiPesananBaru();
    refreshPesanan();
    editBayar->clear();
    editPromo->clear();
}

void MainWindow::batalkanPesanan()
{
    mulaiPesananBaru();
    refreshPesanan();
    editPromo->clear();
}

// ---- Grafik penjualan dengan Qt Charts ----
void MainWindow::tampilGrafik()
{
    QMap<QString, int> data = laporan.getPenjualanMenu();
    if (data.isEmpty()) {
        QMessageBox::information(this, "Grafik Penjualan",
            "Belum ada penjualan. Lakukan transaksi dulu.");
        return;
    }

    QBarSet *set = new QBarSet("Porsi Terjual");
    set->setColor(QColor(PRIMARY));
    set->setBorderColor(QColor(PRIM_LT));
    QStringList kategori;
    for (auto it = data.begin(); it != data.end(); ++it) {
        *set << it.value();
        kategori << it.key();
    }

    QBarSeries *series = new QBarSeries;
    series->append(set);
    series->setLabelsVisible(true);

    QChart *chart = new QChart;
    chart->addSeries(series);
    chart->setTitle("Grafik Penjualan Menu");
    chart->setTitleBrush(QBrush(QColor(TEXT)));
    chart->setBackgroundBrush(QBrush(QColor(CARD)));
    chart->legend()->setVisible(false);

    QBarCategoryAxis *axisX = new QBarCategoryAxis;
    axisX->append(kategori);
    axisX->setLabelsBrush(QBrush(QColor(TEXT2)));
    axisX->setTitleText("Menu");
    axisX->setTitleBrush(QBrush(QColor(TEXT)));
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis;
    axisY->setLabelFormat("%d");
    axisY->setLabelsBrush(QBrush(QColor(TEXT2)));
    axisY->setTitleText("Porsi Terjual");
    axisY->setTitleBrush(QBrush(QColor(TEXT)));
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    QChartView *view = new QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);

    QDialog dlg(this);
    dlg.setWindowTitle("Grafik Penjualan Harian");
    dlg.resize(560, 380);
    QVBoxLayout *lay = new QVBoxLayout(&dlg);
    lay->addWidget(view);
    QLabel *info = new QLabel(
        "Total: Rp " + rupiah(laporan.getTotalPendapatan()) +
        "   |   Transaksi: " + QString::number(laporan.getJumlahTransaksi()) +
        "   |   Terlaris: " + laporan.menuTerlaris());
    info->setStyleSheet("color:" + TEXT2 + ";");
    lay->addWidget(info);
    dlg.exec();
}

void MainWindow::logout()
{
    stack->setCurrentIndex(0);
}

void MainWindow::gantiStatusKafe()
{
    QString s = kafe->getStatus();
    QString baru;
    if (s == "Buka")               baru = "Hampir Tutup";
    else if (s == "Hampir Tutup")  baru = "Tutup";
    else                           baru = "Buka";
    kafe->gantiStatus(baru);
    updateStatusLabel();
}

void MainWindow::updateStatusLabel()
{
    QString s = kafe->getStatus();
    lblStatusKafe->setText(s);
    QString warna = (s == "Buka") ? BUKA : (s == "Hampir Tutup") ? HAMPIR : TUTUP;
    lblStatusKafe->setStyleSheet(
        "color:" + warna + "; font-size:13px; font-weight:bold;");
}

// Menangkap klik pada label status kafe (QLabel tak punya sinyal clicked).
bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == lblStatusKafe && event->type() == QEvent::MouseButtonPress) {
        gantiStatusKafe();
        return true;
    }
    return QMainWindow::eventFilter(obj, event);
}
