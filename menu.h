#ifndef MENU_H
#define MENU_H

#include <QString>

/*
 * Kelas Menu = satu item menu di kafe (mis. Kopi Susu).
 * Menjadi BASE CLASS (kelas induk) bagi MenuPromo.
 */
class Menu
{
protected:   // protected agar bisa diakses subclass (MenuPromo)
    int id;
    QString nama;
    QString kategori;
    double harga;
    int stok;

public:
    // Constructor: semua nilai awal dikirim lewat parameter.
    Menu(int id, QString nama, QString kategori, double harga, int stok);

    // Destructor virtual: wajib pada base class agar objek turunan
    // terhapus dengan benar saat dihapus lewat pointer Menu*.
    virtual ~Menu() {}

    // virtual: agar bisa di-OVERRIDE oleh subclass (polymorphism).
    virtual double getHarga() const;

    bool tersedia() const;
    void kurangiStok(int jumlah);

    int getId() const;
    QString getNama() const;
    QString getKategori() const;
    int getStok() const;
};

#endif // MENU_H
