#ifndef ITEMPESANAN_H
#define ITEMPESANAN_H

#include "menu.h"

/*
 * Kelas ItemPesanan = satu baris dalam pesanan (menu + jumlah).
 * Menyimpan Menu* (pointer) agar harga polymorphic (Menu/MenuPromo)
 * terbaca dengan benar.
 */
class ItemPesanan
{
private:
    Menu *menu;        // pointer ke objek Menu di Kafe
    int jumlah;
    double subtotal;

public:
    ItemPesanan(Menu *menu, int jumlah);

    double hitungSubtotal() const;
    void tambahJumlah(int n);

    Menu *getMenu() const;
    int getJumlah() const;
    double getSubtotal() const;
};

#endif // ITEMPESANAN_H
