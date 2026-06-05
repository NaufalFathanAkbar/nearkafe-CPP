#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QTableWidget>
#include <QLabel>
#include <QVector>

#include "kafe.h"
#include "kasir.h"
#include "pesanan.h"
#include "laporanharian.h"

/*
 * MainWindow = jendela utama aplikasi (GUI Qt Widgets).
 * Menggabungkan semua kelas: Kafe, Menu, Kasir, Pesanan,
 * ItemPesanan, Pembayaran, LaporanHarian.
 * (Versi C++ dari NearKafeApp.java)
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void cobaLogin();
    void logout();
    void tambahKeMenu(int indexMenu);
    void terapkanPromo();
    void prosesBayar();
    void batalkanPesanan();
    void tampilGrafik();
    void gantiStatusKafe();
    void easterEggLogo();

private:
    // Data aplikasi
    Kafe *kafe;
    QVector<Kasir> daftarKasir;
    LaporanHarian laporan;
    Pesanan *pesananAktif = nullptr;
    Kasir *kasirLogin = nullptr;
    int idPesananBerikut = 1;
    int logoKlik = 0;

    // Komponen GUI
    QStackedWidget *stack;
    QWidget *halamanLogin;
    QWidget *halamanPOS;
    QComboBox *comboKasir;
    QLineEdit *editPassword;
    QTableWidget *tabelPesanan;
    QLineEdit *editPromo;
    QLineEdit *editBayar;
    QLabel *lblSubtotal;
    QLabel *lblDiskon;
    QLabel *lblTotal;
    QLabel *lblStatusKafe;
    QLabel *lblKasir;

    // Helper pembuat halaman
    void buatHalamanLogin();
    void buatHalamanPOS();
    void mulaiPesananBaru();
    void refreshPesanan();
    void updateStatusLabel();
    QString rupiah(double nilai) const;
};

#endif // MAINWINDOW_H
