#ifndef PESANAN_H
#define PESANAN_H

#include <QVector>
#include "itempesanan.h"
#include "menu.h"
#include "kasir.h"

/*
 * Kelas Pesanan = satu transaksi (banyak ItemPesanan + diskon).
 */
class Pesanan
{
private:
    int idPesanan;
    QVector<ItemPesanan> daftarItem;
    Kasir kasir;
    double diskon;

public:
    Pesanan(int idPesanan, Kasir kasir);

    // ===== FUNCTION OVERLOADING =====
    void tambahItem(Menu *menu);              // overload 1: jumlah dianggap 1
    void tambahItem(Menu *menu, int jumlah);  // overload 2: jumlah eksplisit

    double hitungSubtotal() const;
    double hitungTotal() const;

    // ===== OPERATOR OVERLOADING =====
    // Menjumlahkan subtotal dua pesanan (mirip operator+ pada ETS).
    double operator+(const Pesanan &lain) const;

    void setDiskon(double diskon);
    bool kosong() const;

    int getIdPesanan() const;
    QVector<ItemPesanan> getDaftarItem() const;
    Kasir getKasir() const;
    double getDiskon() const;
};

#endif // PESANAN_H
