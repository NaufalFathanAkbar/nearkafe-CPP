# NearKafe POS — Versi C++ (Qt)

Aplikasi kasir (Point of Sale) untuk **Owner Panel NearKafe**.
Tugas Pengganti EAS — Pemrograman Berorientasi Objek (PBO).
Versi C++ ini adalah terjemahan langsung dari versi Java — struktur kelasnya sama persis.

Kelompok — Informatika UPNVJT 2026:
- Naufal Fathan Akbar (24081010222)
- Nur Azizah Dwi Kartini Putri (24081010161)
- Agnesia Betania Saragih (24081010020)

---

## Isi (7 kelas — syarat minimal 5 terpenuhi)

| File (.h / .cpp) | Peran |
|------|-------|
| `menu` | Base class item menu (nama, harga, stok) |
| `menupromo` | Turunan Menu (inheritance + override + operator overloading) |
| `kafe` | Data kafe + daftar menu + status Buka/Tutup |
| `itempesanan` | Satu baris pesanan (menu + jumlah) |
| `pesanan` | Satu transaksi (banyak item + diskon) |
| `kasir` | Akun kasir = anggota kelompok (login) |
| `pembayaran` | Hitung kembalian |
| `laporanharian` | Rekap penjualan untuk grafik |
| `mainwindow` | GUI utama (Qt Widgets) |
| `main.cpp` | Titik mulai program |

Menggunakan **pustaka internal C++/Qt**: Qt Widgets + **Qt Charts** (untuk grafik).

---

## Cara menjalankan di Qt Creator

1. Buka **Qt Creator** → **File > Open File or Project**.
2. Pilih file **`NearKafePOS.pro`**.
3. Saat diminta memilih "Kit", pilih kit Desktop yang tersedia → **Configure Project**.
4. Tekan tombol **Run** (ikon segitiga hijau) atau **Ctrl+R**.
5. Aplikasi terbuka di layar Login.

> Login: pilih nama kasir, password default semua kasir = **1234**.

### Penting: pastikan modul Qt Charts terpasang
File `.pro` sudah memuat baris `QT += charts`. Jika muncul error
"Qt Charts not found", buka **Qt Maintenance Tool** dan pasang komponen
**Qt Charts** untuk versi Qt kalian (biasanya sudah tersedia di Qt 5.7+).

---

## Cara menjalankan lewat terminal (Linux)

```bash
cd NearKafe-Qt
mkdir build && cd build
qmake ../NearKafePOS.pro
make
./NearKafePOS
```

---

## Fitur & keunikan (sama dengan versi Java)

- **Tema NearKafe** (dark mode, oranye #C8831A, tagline asli).
- **Branding**: 3 anggota jadi akun kasir (lengkap NPM); nama tim di struk & "Tentang Kami".
- **Status Live Kafe** (Buka / Hampir Tutup / Tutup) — klik label status di pojok kanan atas.
- **Grafik penjualan** (tombol "Grafik Penjualan") — memakai **Qt Charts**.
- **Struk otomatis** berkop NearKafe + footer nama kelompok.

### Easter egg (untuk presentasi)
1. Di layar Login, **klik logo "NearKafe" 5x** → muncul "Tentang Kami".
2. Di kolom **Kode**, ketik **NPM** salah satu anggota → diskon 50% + pesan rahasia.
3. Ketik **RUNGKUT** di kolom Kode → diskon 30% (ode ke kawasan Rungkut).

---

## Konsep OOP yang ditunjukkan ke dosen

- **Constructor**: `Menu::Menu(int id, QString nama, ...)` di `menu.cpp`.
- **Fungsi (method)**: `hitungTotal()` di `pesanan.cpp`, `hitungKembalian()` di `pembayaran.cpp`.
- **Inheritance**: `class MenuPromo : public Menu` di `menupromo.h/.cpp`.
- **Function Overloading**: `tambahItem(Menu*)` & `tambahItem(Menu*, int)` di `pesanan.cpp`.
- **Operator Overloading**: `operator+` di `pesanan.cpp`.
- **Parameter**: `tambahItem(const Menu &menu, int jumlah)` di `pesanan.cpp`.

> Catatan beda Java vs C++: di C++ setiap kelas dipisah jadi 2 file —
> file **`.h`** (header, berisi deklarasi/"daftar isi" kelas) dan
> file **`.cpp`** (implementasi/"isi" fungsinya). Konsep OOP-nya sama.
