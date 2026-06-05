#include "kasir.h"

// Constructor
Kasir::Kasir(int id, QString nama, QString npm, QString password)
{
    this->id = id;
    this->nama = nama;
    this->npm = npm;
    this->password = password;
}

// Fungsi login: true bila password cocok.
bool Kasir::login(QString passwordInput) const
{
    return this->password == passwordInput;
}

// ---- Getter ----
int Kasir::getId() const       { return id; }
QString Kasir::getNama() const { return nama; }
QString Kasir::getNpm() const  { return npm; }
