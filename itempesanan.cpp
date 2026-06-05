#include "itempesanan.h"

ItemPesanan::ItemPesanan(Menu *menu, int jumlah)
{
    this->menu = menu;
    this->jumlah = jumlah;
    this->subtotal = hitungSubtotal();
}

// getHarga() dipanggil lewat pointer -> polymorphic (bisa harga promo).
double ItemPesanan::hitungSubtotal() const
{
    return menu->getHarga() * jumlah;
}

void ItemPesanan::tambahJumlah(int n)
{
    this->jumlah = this->jumlah + n;
    this->subtotal = hitungSubtotal();
}

Menu *ItemPesanan::getMenu() const { return menu; }
int ItemPesanan::getJumlah() const  { return jumlah; }
double ItemPesanan::getSubtotal() const { return subtotal; }
