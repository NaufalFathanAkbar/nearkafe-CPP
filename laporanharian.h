#ifndef LAPORANHARIAN_H
#define LAPORANHARIAN_H

#include <QString>
#include <QMap>
#include "pesanan.h"

/*
 * Kelas LaporanHarian = rekap penjualan dalam sehari.
 * Mengumpulkan semua Pesanan menjadi data untuk grafik penjualan.
 * (Versi C++ dari LaporanHarian.java)
 */
class LaporanHarian
{
private:
    double totalPendapatan;
    int jumlahTransaksi;
    QMap<QString, int> penjualanMenu;   // nama menu -> jumlah terjual

public:
    // Constructor
    LaporanHarian();

    void tambahPesanan(const Pesanan &p);  // parameter: objek Pesanan
    QString menuTerlaris() const;          // menu dengan penjualan terbanyak

    // Getter
    double getTotalPendapatan() const;
    int getJumlahTransaksi() const;
    QMap<QString, int> getPenjualanMenu() const;
};

#endif // LAPORANHARIAN_H
