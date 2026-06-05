#include "laporanharian.h"

// Constructor
LaporanHarian::LaporanHarian()
{
    totalPendapatan = 0;
    jumlahTransaksi = 0;
}

// Menambahkan satu pesanan ke rekap (parameter: objek Pesanan).
void LaporanHarian::tambahPesanan(const Pesanan &p)
{
    totalPendapatan = totalPendapatan + p.hitungTotal();
    jumlahTransaksi = jumlahTransaksi + 1;
    for (const ItemPesanan &item : p.getDaftarItem()) {
        QString nama = item.getMenu()->getNama();
        int lama = penjualanMenu.value(nama, 0);
        penjualanMenu[nama] = lama + item.getJumlah();
    }
}

// Fungsi: cari menu dengan penjualan terbanyak.
QString LaporanHarian::menuTerlaris() const
{
    QString terlaris = "-";
    int max = 0;
    for (auto it = penjualanMenu.begin(); it != penjualanMenu.end(); ++it) {
        if (it.value() > max) {
            max = it.value();
            terlaris = it.key();
        }
    }
    return terlaris;
}

// ---- Getter ----
double LaporanHarian::getTotalPendapatan() const { return totalPendapatan; }
int LaporanHarian::getJumlahTransaksi() const    { return jumlahTransaksi; }
QMap<QString, int> LaporanHarian::getPenjualanMenu() const { return penjualanMenu; }
