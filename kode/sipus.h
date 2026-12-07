#ifndef SIPUS_H
#define SIPUS_H
#include <string>
using namespace std;

const int JML_KATEGORI = 5;   // ukuran baris rekap
const int JML_BULAN = 12;     // ukuran kolom rekap
const int MAKS_PINJAM = 3;    // batas maksimal buku per anggota
const int DENDA_HARIAN = 1000;// tarif denda keterlambatan (rupiah per hari)
const int LAMA_PINJAM = 7;    // durasi maksimal peminjaman (hari)
const string NAMA_KATEGORI[JML_KATEGORI] =
    {"Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

// Menyimpan komponen tanggal kalender Gregorian
struct Tanggal {
    int hari, bulan, tahun;
};

// Menyimpan data master koleksi buku perpustakaan
struct Buku {
    string kode;        // format unik "BK-001"
    string judul;       // judul buku
    string penulis;     // nama penulis
    int kategori;       // indeks kategori 0..JML_KATEGORI-1
    int tahun;          // tahun terbit
    int stok;           // jumlah eksemplar yang tersedia saat ini
    int totalDipinjam;  // statistik total kali buku dipinjam
};

// Menyimpan data anggota perpustakaan
struct Anggota {
    string id;          // format unik "AG-001"
    string nama;        // nama lengkap anggota
    string prodi;       // program studi anggota
    int sedangPinjam;   // jumlah buku yang sedang aktif dipinjam (maks MAKS_PINJAM)
};

// Menyimpan catatan transaksi peminjaman dan pengembalian
struct Transaksi {
    int nomor;          // nomor urut transaksi
    string idAnggota;   // referensi ID anggota peminjam
    string kodeBuku;    // referensi kode buku yang dipinjam
    Tanggal tglPinjam;  // tanggal buku dipinjam (struct bersarang)
    Tanggal tglKembali; // tanggal buku dikembalikan (diisi saat selesai)
    bool selesai;       // status transaksi: false = aktif, true = sudah kembali
    int denda;          // nominal denda keterlambatan dalam rupiah
};

// Pembungkus array dinamis: alamat pointer, jumlah elemen (n), dan kapasitas
struct DaftarBuku      { Buku* data;      int n, kapasitas; };
struct DaftarAnggota   { Anggota* data;   int n, kapasitas; };
struct DaftarTransaksi { Transaksi* data; int n, kapasitas; };

// Fitur Tambahan C: Simpul linked list untuk antrean reservasi buku saat stok 0
struct SimpulReservasi {
    string idAnggota;
    string kodeBuku;
    Tanggal tglReservasi;
    SimpulReservasi* next;
};

// Pembungkus struktur data queue berbasis singly linked list
struct AntreanReservasi {
    SimpulReservasi* head;
    SimpulReservasi* tail;
    int jumlah;
};

// Fitur Tambahan D: Simpul stack (LIFO) untuk membatalkan transaksi terakhir
struct SimpulUndo {
    string jenisAksi;   // "PINJAM" atau "KEMBALIKAN"
    Transaksi snapshot; // salinan data transaksi untuk pemulihan state
    SimpulUndo* next;
};

// Pembungkus struktur data stack manual
struct StackUndo {
    SimpulUndo* top;
    int jumlah;
};

// Menggandakan kapasitas array dinamis secara manual saat penuh
template <class T> void perbesar(T*& data, int n, int& kapasitas) {
    T* baru = new T[kapasitas * 2];
    for (int i = 0; i < n; i++) baru[i] = data[i];
    delete[] data;
    data = baru;
    kapasitas *= 2;
}

// Fungsi bantu utilitas & penyimpanan berkas (util.cpp)
string keHurufKecil(string s);
bool tanggalValid(const Tanggal& t);
Tanggal tambahHari(Tanggal t, int hari);
bool formatKode(const string& k, const string& awalan);   // validasi "BK-001" / "AG-001"
int bacaAngka(const string& prompt, int lo, int hi);
string bacaTeks(const string& prompt);
Tanggal bacaTanggal(const string& prompt);

// Fitur Tambahan A: Penyimpanan dan pemuatan data ke/dari berkas teks (<fstream>)
bool simpanSemuaData(const DaftarBuku& b, const DaftarAnggota& a, const DaftarTransaksi& t,
                     const string& awalanBerkas = "sipus");
bool muatSemuaData(DaftarBuku& b, DaftarAnggota& a, DaftarTransaksi& t,
                   const string& awalanBerkas = "sipus");

// Modul Buku  (Sarah / Mahasiswa A)
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
void bebaskan(DaftarBuku& d);
bool tambahBuku(DaftarBuku& d, const Buku& b);
bool ubahBuku(DaftarBuku& d, const string& kode, const Buku& baru);
bool hapusBuku(DaftarBuku& d, const string& kode);
Buku* cariKode(DaftarBuku& d, const string& kode);
void tampilkanSemuaBuku(const DaftarBuku& d);
int cariJudul(const DaftarBuku& d, const string& kata);   // mengembalikan jumlah cocok
void urutkanKode(DaftarBuku& d);
void urutkanJudul(DaftarBuku& d);
void urutkanDipinjam(DaftarBuku& d);
int binarySearchKode(const Buku arr[], int kiri, int kanan, const string& kode);

// Fitur Tambahan B: Pengurutan Merge Sort rekursif & penghitung perbandingan
void selectionSortJudul(DaftarBuku& d, int& perbandingan);
void mergeSortJudul(DaftarBuku& d, int& perbandingan);

// Modul Anggota & Transaksi (Kesya / Mahasiswa B)
void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id, const string& nama, const string& prodi);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
void tampilkanSemuaAnggota(const DaftarAnggota& d);

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
// alasan diisi pesan kesalahan bila fungsi mengembalikan false; undoStack opsional mencatat riwayat undo
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl,
                string* alasan = nullptr, StackUndo* undoStack = nullptr);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl, string* alasan = nullptr,
                    StackUndo* undoStack = nullptr);
void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali, int& hariTelat, int& denda);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);
Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor);
bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kodeBuku);
void tampilkanTransaksi(const DaftarTransaksi& t, bool hanyaAktif);
int totalDendaRekursif(const Transaksi arr[], int n);
int riwayatRekursif(const Transaksi arr[], int n, const string& idAnggota);

// Fitur Tambahan C: Antrean reservasi buku (linked list)
void inisialisasi(AntreanReservasi& q);
void bebaskan(AntreanReservasi& q);
bool tambahReservasi(AntreanReservasi& q, const DaftarBuku& b, const DaftarAnggota& a,
                     const string& idAg, const string& kodeBk, const Tanggal& tgl,
                     string* alasan = nullptr);
bool prosesReservasiBerikutnya(AntreanReservasi& q, const string& kodeBk, string& idAnggotaTerpilih);
void tampilkanReservasi(const AntreanReservasi& q);

// Fitur Tambahan D: Fitur undo transaksi terakhir (stack)
void inisialisasi(StackUndo& s);
void bebaskan(StackUndo& s);
void pushUndo(StackUndo& s, const string& jenisAksi, const Transaksi& snapshot);
bool undoTransaksiTerakhir(StackUndo& s, DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                           string& infoUndo);

// Modul Laporan Rekap 2D (transaksi.cpp)
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][JML_BULAN], int tahun = 0);
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[], int tahun = 0);

#endif