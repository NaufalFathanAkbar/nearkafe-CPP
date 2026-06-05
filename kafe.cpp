#include "kafe.h"

Kafe::Kafe(QString nama, QString alamat, QString status)
{
    this->nama = nama;
    this->alamat = alamat;
    this->status = status;
}

// Destructor: hapus semua objek Menu yang dibuat dengan new.
Kafe::~Kafe()
{
    for (Menu *m : daftarMenu) {
        delete m;
    }
}

void Kafe::tambahMenu(Menu *m)        { daftarMenu.append(m); }
void Kafe::gantiStatus(QString s)     { this->status = s; }

QString Kafe::getNama() const   { return nama; }
QString Kafe::getAlamat() const { return alamat; }
QString Kafe::getStatus() const { return status; }
QVector<Menu*> &Kafe::getDaftarMenu() { return daftarMenu; }
