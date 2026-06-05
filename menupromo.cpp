#include "menupromo.h"

// Constructor turunan: ": Menu(...)" memanggil constructor induk.
MenuPromo::MenuPromo(int id, QString nama, QString kategori,
                     double harga, int stok, double persenDiskon)
    : Menu(id, nama, kategori, harga, stok)
{
    this->persenDiskon = persenDiskon;
}

// Override: harga sudah termasuk potongan promo.
double MenuPromo::getHarga() const
{
    return harga * (1 - persenDiskon);   // 'harga' diwarisi dari Menu (protected)
}

double MenuPromo::getHargaAsli() const   { return harga; }
double MenuPromo::getPersenDiskon() const { return persenDiskon; }
