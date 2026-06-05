#include "pesanan.h"

Pesanan::Pesanan(int idPesanan, Kasir kasir) : kasir(kasir)
{
    this->idPesanan = idPesanan;
    this->diskon = 0;
}

// Overload 1: tanpa jumlah -> default 1 (memanggil overload kedua).
void Pesanan::tambahItem(Menu *menu)
{
    tambahItem(menu, 1);
}

// Overload 2: dengan jumlah eksplisit.
void Pesanan::tambahItem(Menu *menu, int jumlah)
{
    for (int i = 0; i < daftarItem.size(); i++) {
        if (daftarItem[i].getMenu()->getId() == menu->getId()) {
            daftarItem[i].tambahJumlah(jumlah);
            return;
        }
    }
    daftarItem.append(ItemPesanan(menu, jumlah));
}

double Pesanan::hitungSubtotal() const
{
    double total = 0;
    for (const ItemPesanan &item : daftarItem) {
        total = total + item.getSubtotal();
    }
    return total;
}

double Pesanan::hitungTotal() const
{
    double total = hitungSubtotal() - diskon;
    if (total < 0) total = 0;
    return total;
}

// OPERATOR OVERLOADING: p1 + p2 menghasilkan jumlah subtotal keduanya.
double Pesanan::operator+(const Pesanan &lain) const
{
    return this->hitungSubtotal() + lain.hitungSubtotal();
}

void Pesanan::setDiskon(double diskon) { this->diskon = diskon; }
bool Pesanan::kosong() const           { return daftarItem.isEmpty(); }

int Pesanan::getIdPesanan() const                 { return idPesanan; }
QVector<ItemPesanan> Pesanan::getDaftarItem() const { return daftarItem; }
Kasir Pesanan::getKasir() const                   { return kasir; }
double Pesanan::getDiskon() const                 { return diskon; }
