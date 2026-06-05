#ifndef KASIR_H
#define KASIR_H

#include <QString>

/*
 * Kelas Kasir = pegawai yang login dan melayani transaksi.
 * Ketiga anggota kelompok menjadi akun kasir (lengkap NPM)
 * -> bagian "branding" keunikan kelompok.
 * (Versi C++ dari Kasir.java)
 */
class Kasir
{
private:
    int id;
    QString nama;
    QString npm;
    QString password;

public:
    // Constructor
    Kasir(int id, QString nama, QString npm, QString password);

    // Fungsi login: bandingkan password input (parameter) dengan tersimpan.
    bool login(QString passwordInput) const;

    // Getter
    int getId() const;
    QString getNama() const;
    QString getNpm() const;
};

#endif // KASIR_H
