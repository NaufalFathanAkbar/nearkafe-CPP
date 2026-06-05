#ifndef PEMBAYARAN_H
#define PEMBAYARAN_H

#include <QString>
#include "pesanan.h"

/*
 * Kelas Pembayaran = proses bayar untuk sebuah Pesanan.
 * Menghitung kembalian dari uang yang dibayarkan.
 * (Versi C++ dari Pembayaran.java)
 */
class Pembayaran
{
private:
    Pesanan pesanan;
    double jumlahBayar;
    QString metode;
    double kembalian;

public:
    // Constructor: pesanan mana, dibayar berapa, metode apa (parameter).
    Pembayaran(Pesanan pesanan, double jumlahBayar, QString metode);

    // Fungsi: kembalian = uang bayar (parameter) - total pesanan.
    double hitungKembalian(double bayar) const;
    bool cukup() const;   // apakah uang bayar cukup?

    // Getter
    double getJumlahBayar() const;
    QString getMetode() const;
    double getKembalian() const;
    Pesanan getPesanan() const;
};

#endif // PEMBAYARAN_H
