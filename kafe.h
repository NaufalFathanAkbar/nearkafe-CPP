#ifndef KAFE_H
#define KAFE_H

#include <QString>
#include <QVector>
#include "menu.h"

/*
 * Kelas Kafe = kafe yang dikelola owner.
 * Menyimpan daftar menu sebagai ARRAY OF OBJECTS (QVector<Menu*>)
 * agar mendukung polymorphism (Menu maupun MenuPromo).
 */
class Kafe
{
private:
    QString nama;
    QString alamat;
    QString status;
    QVector<Menu*> daftarMenu;   // pointer agar polymorphism bekerja

public:
    Kafe(QString nama, QString alamat, QString status);
    ~Kafe();                     // hapus semua Menu* saat Kafe dihancurkan

    void tambahMenu(Menu *m);    // parameter pointer Menu
    void gantiStatus(QString statusBaru);

    QString getNama() const;
    QString getAlamat() const;
    QString getStatus() const;
    QVector<Menu*> &getDaftarMenu();
};

#endif // KAFE_H
