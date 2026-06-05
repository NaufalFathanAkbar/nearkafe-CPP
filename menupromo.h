#ifndef MENUPROMO_H
#define MENUPROMO_H

#include "menu.h"

/*
 * Kelas MenuPromo = turunan (subclass) dari Menu — INHERITANCE.
 * Polanya mirip Usaha -> UsahaFranchise pada tugas ETS.
 *
 * MenuPromo meng-OVERRIDE getHarga() agar otomatis mengembalikan
 * harga yang sudah dipotong diskon promo (polymorphism).
 */
class MenuPromo : public Menu
{
private:
    double persenDiskon;   // 0.25 = diskon 25%

public:
    // Constructor: memanggil constructor induk (Menu) lalu set diskon.
    MenuPromo(int id, QString nama, QString kategori,
              double harga, int stok, double persenDiskon);

    // OVERRIDE getHarga() dari base class.
    double getHarga() const override;

    double getHargaAsli() const;       // harga sebelum diskon
    double getPersenDiskon() const;
};

#endif // MENUPROMO_H
