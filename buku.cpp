// F1,F5,F6 kelola buku, pencarian, pengurutan
#include <iostream>
#include <iomanip>
#include "sipus.h"

void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

static bool dataSah(const Buku& b) {
    return b.kategori >= 0 && b.kategori < JML_KATEGORI &&
           b.tahun >= 1000 && b.tahun <= 2100 && b.stok >= 0;
}

bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!formatKode(b.kode, "BK-") || !dataSah(b)) return false;
    if (cariKode(d, b.kode) != nullptr) return false;      // kode harus unik
    if (d.n == d.kapasitas) perbesar(d.data, d.n, d.kapasitas);
    d.data[d.n++] = b;
    return true;
}

bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr || !dataSah(baru)) return false;
    p->judul = baru.judul;
    p->penulis = baru.penulis;
    p->kategori = baru.kategori;
    p->tahun = baru.tahun;
    p->stok = baru.stok;                                    // kode & totalDipinjam tetap
    return true;
}

bool hapusBuku(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) {
            for (int j = i; j < d.n - 1; j++) d.data[j] = d.data[j + 1];   // geser kiri
            d.n--;
            return true;
        }
    return false;
}

static void barisBuku(const Buku& b) {
    cout << left << setw(8) << b.kode << setw(28) << b.judul << setw(16) << b.penulis
         << setw(13) << NAMA_KATEGORI[b.kategori] << setw(7) << b.tahun
         << right << setw(5) << b.stok << setw(10) << b.totalDipinjam << "\n";
}

void tampilkanSemuaBuku(const DaftarBuku& d) {
    cout << left << setw(8) << "Kode" << setw(28) << "Judul" << setw(16) << "Penulis"
         << setw(13) << "Kategori" << setw(7) << "Tahun"
         << right << setw(5) << "Stok" << setw(10) << "Dipinjam" << "\n";
    for (int i = 0; i < d.n; i++) barisBuku(d.data[i]);
    cout << "Jumlah: " << d.n << " buku (kapasitas array: " << d.kapasitas << ")\n";
}

// F5: cari potongan judul, tidak peka huruf besar/kecil
int cariJudul(const DaftarBuku& d, const string& kata) {
    string cari = keHurufKecil(kata);
    int ketemu = 0;
    for (int i = 0; i < d.n; i++)
        if (keHurufKecil(d.data[i].judul).find(cari) != string::npos) {
            barisBuku(d.data[i]);
            ketemu++;
        }
    return ketemu;
}

// F5: binary search REKURSIF 
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;                           // basis: tidak ada
    int tengah = (kiri + kanan) / 2;
    if (arr[tengah].kode == kode) return tengah;           // basis: ketemu
    if (kode < arr[tengah].kode) return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

// 1 = kode, 2 = judul, 3 = paling sering dipinjam
static bool lebihAwal(const Buku& a, const Buku& b, int kriteria) {
    if (kriteria == 1) return a.kode < b.kode;
    if (kriteria == 2) return keHurufKecil(a.judul) < keHurufKecil(b.judul);
    return a.totalDipinjam > b.totalDipinjam;
}

// F6: selection sort manual; yang ditukar adalah seluruh struct Buku
static void urutkan(DaftarBuku& d, int kriteria) {
    for (int i = 0; i < d.n - 1; i++) {
        int terpilih = i;
        for (int j = i + 1; j < d.n; j++)
            if (lebihAwal(d.data[j], d.data[terpilih], kriteria)) terpilih = j;
        Buku sementara = d.data[i];
        d.data[i] = d.data[terpilih];
        d.data[terpilih] = sementara;
    }
}
void urutkanKode(DaftarBuku& d)     { urutkan(d, 1); }
void urutkanJudul(DaftarBuku& d)    { urutkan(d, 2); }
void urutkanDipinjam(DaftarBuku& d) { urutkan(d, 3); }