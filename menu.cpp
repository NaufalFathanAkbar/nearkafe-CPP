#include "menu.h"

// Constructor: mengisi semua atribut dari parameter.
Menu::Menu(int id, QString nama, QString kategori, double harga, int stok)
{
    this->id = id;
    this->nama = nama;
    this->kategori = kategori;
    this->harga = harga;
    this->stok = stok;
}

// Implementasi getHarga() base class (dasar, tanpa diskon).
double Menu::getHarga() const
{
    return harga;
}

bool Menu::tersedia() const
{
    return stok > 0;
}

void Menu::kurangiStok(int jumlah)
{
    if (jumlah <= stok) {
        stok = stok - jumlah;
    }
}

int Menu::getId() const          { return id; }
QString Menu::getNama() const    { return nama; }
QString Menu::getKategori() const { return kategori; }
int Menu::getStok() const        { return stok; }
