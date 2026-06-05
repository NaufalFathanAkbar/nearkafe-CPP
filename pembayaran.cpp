#include "pembayaran.h"

// Constructor: kembalian langsung dihitung saat objek dibuat.
Pembayaran::Pembayaran(Pesanan pesanan, double jumlahBayar, QString metode)
    : pesanan(pesanan)
{
    this->jumlahBayar = jumlahBayar;
    this->metode = metode;
    this->kembalian = hitungKembalian(jumlahBayar);
}

// Fungsi: kembalian = uang bayar (parameter) - total pesanan.
double Pembayaran::hitungKembalian(double bayar) const
{
    return bayar - pesanan.hitungTotal();
}

// Mengecek apakah uang bayar cukup.
bool Pembayaran::cukup() const
{
    return jumlahBayar >= pesanan.hitungTotal();
}

// ---- Getter ----
double Pembayaran::getJumlahBayar() const { return jumlahBayar; }
QString Pembayaran::getMetode() const     { return metode; }
double Pembayaran::getKembalian() const   { return kembalian; }
Pesanan Pembayaran::getPesanan() const    { return pesanan; }
