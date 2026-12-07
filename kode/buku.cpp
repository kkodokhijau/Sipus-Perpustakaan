// Modul Buku (F1, F5, F6, dan Fitur Tambahan B: Merge Sort Rekursif)
#include <iostream>
#include <iomanip>
#include "sipus.h"

// Mengalokasikan array dinamis buku dengan kapasitas awal tertentu
void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

// Membebaskan memori array dinamis buku dan mereset pointer ke nullptr
void bebaskan(DaftarBuku& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

// Mencari record buku berdasarkan kode secara linear; mengembalikan pointer ke record
Buku* cariKode(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) return &d.data[i];
    return nullptr;
}

// Memvalidasi rentang kategori, tahun terbit, dan stok buku
static bool dataSah(const Buku& b) {
    return b.kategori >= 0 && b.kategori < JML_KATEGORI &&
           b.tahun >= 1000 && b.tahun <= 2100 && b.stok >= 0;
}

// F1: Menambahkan buku baru ke daftar dinamis dengan validasi format & keunikan kode
bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (!formatKode(b.kode, "BK-") || !dataSah(b)) return false;
    if (cariKode(d, b.kode) != nullptr) return false;      // kode harus unik
    if (d.n == d.kapasitas) perbesar(d.data, d.n, d.kapasitas);
    d.data[d.n++] = b;
    return true;
}

// F1: Mengubah atribut buku tanpa mengubah kode maupun statistik totalDipinjam
bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru) {
    Buku* p = cariKode(d, kode);
    if (p == nullptr || !dataSah(baru)) return false;
    p->judul = baru.judul;
    p->penulis = baru.penulis;
    p->kategori = baru.kategori;
    p->tahun = baru.tahun;
    p->stok = baru.stok;
    return true;
}

// F1: Menghapus buku dari array dinamis dan menggeser elemen di belakangnya
bool hapusBuku(DaftarBuku& d, const string& kode) {
    for (int i = 0; i < d.n; i++)
        if (d.data[i].kode == kode) {
            for (int j = i; j < d.n - 1; j++) d.data[j] = d.data[j + 1];   // geser kiri
            d.n--;
            return true;
        }
    return false;
}

// Mencetak satu baris informasi buku dalam format kolom rapi
static void barisBuku(const Buku& b) {
    cout << left << setw(8) << b.kode << setw(28) << b.judul << setw(16) << b.penulis
         << setw(13) << NAMA_KATEGORI[b.kategori] << setw(7) << b.tahun
         << right << setw(5) << b.stok << setw(10) << b.totalDipinjam << "\n";
}

// F1: Menampilkan seluruh data buku dalam bentuk tabel
void tampilkanSemuaBuku(const DaftarBuku& d) {
    cout << left << setw(8) << "Kode" << setw(28) << "Judul" << setw(16) << "Penulis"
         << setw(13) << "Kategori" << setw(7) << "Tahun"
         << right << setw(5) << "Stok" << setw(10) << "Dipinjam" << "\n";
    for (int i = 0; i < d.n; i++) barisBuku(d.data[i]);
    cout << "Jumlah: " << d.n << " buku (kapasitas array: " << d.kapasitas << ")\n";
}

// F5: Mencari potongan judul buku secara tidak peka huruf besar/kecil (case-insensitive)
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

// F5: Pencarian kode buku menggunakan algoritma binary search rekursif
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode) {
    if (kiri > kanan) return -1;                           // basis: rentang habis
    int tengah = kiri + (kanan - kiri) / 2;
    if (arr[tengah].kode == kode) return tengah;           // basis: kode ditemukan
    if (kode < arr[tengah].kode) return binarySearchKode(arr, kiri, tengah - 1, kode);
    return binarySearchKode(arr, tengah + 1, kanan, kode);
}

// Pembanding kriteria pengurutan: 1 = kode, 2 = judul, 3 = terbanyak dipinjam
static bool lebihAwal(const Buku& a, const Buku& b, int kriteria) {
    if (kriteria == 1) return a.kode < b.kode;
    if (kriteria == 2) return keHurufKecil(a.judul) < keHurufKecil(b.judul);
    return a.totalDipinjam > b.totalDipinjam;
}

// F6: Selection sort manual yang menukar seluruh record struct Buku
static void urutkan(DaftarBuku& d, int kriteria, int* perbandingan = nullptr) {
    if (perbandingan != nullptr) *perbandingan = 0;
    for (int i = 0; i < d.n - 1; i++) {
        int terpilih = i;
        for (int j = i + 1; j < d.n; j++) {
            if (perbandingan != nullptr) (*perbandingan)++;
            if (lebihAwal(d.data[j], d.data[terpilih], kriteria)) terpilih = j;
        }
        Buku sementara = d.data[i];
        d.data[i] = d.data[terpilih];
        d.data[terpilih] = sementara;
    }
}
void urutkanKode(DaftarBuku& d)     { urutkan(d, 1); }
void urutkanJudul(DaftarBuku& d)    { urutkan(d, 2); }
void urutkanDipinjam(DaftarBuku& d) { urutkan(d, 3); }

void selectionSortJudul(DaftarBuku& d, int& perbandingan) {
    urutkan(d, 2, &perbandingan);
}

// Fitur Tambahan B: Prosedur penggabungan (merge) dua sub-array terurut berdasarkan judul
static void mergeJudul(Buku arr[], int kiri, int tengah, int kanan, int& perbandingan) {
    int n1 = tengah - kiri + 1;
    int n2 = kanan - tengah;
    Buku* L = new Buku[n1];
    Buku* R = new Buku[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[kiri + i];
    for (int j = 0; j < n2; j++) R[j] = arr[tengah + 1 + j];

    int i = 0, j = 0, k = kiri;
    while (i < n1 && j < n2) {
        perbandingan++;
        if (keHurufKecil(L[i].judul) <= keHurufKecil(R[j].judul)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

// Fungsi rekursif divide-and-conquer untuk Merge Sort judul buku
static void mergeSortRekursif(Buku arr[], int kiri, int kanan, int& perbandingan) {
    if (kiri >= kanan) return; // basis: 0 atau 1 elemen
    int tengah = kiri + (kanan - kiri) / 2;
    mergeSortRekursif(arr, kiri, tengah, perbandingan);
    mergeSortRekursif(arr, tengah + 1, kanan, perbandingan);
    mergeJudul(arr, kiri, tengah, kanan, perbandingan);
}

// Mengurutkan daftar buku berdasarkan judul dengan Merge Sort dan mencatat jumlah perbandingan
void mergeSortJudul(DaftarBuku& d, int& perbandingan) {
    perbandingan = 0;
    if (d.n > 1) {
        mergeSortRekursif(d.data, 0, d.n - 1, perbandingan);
    }
}