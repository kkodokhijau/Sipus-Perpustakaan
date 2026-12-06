#ifndef SIPUS_H
#define SIPUS_H
#include <string>
using namespace std;

const int JML_KATEGORI = 5;   // ukuran baris rekap
const int JML_BULAN = 12;     // ukuran kolom rekap
const int MAKS_PINJAM = 3;    // batas buku/anggota
const int DENDA_HARIAN = 1000;// rupiah per hari
const int LAMA_PINJAM = 7;    // hari
const string NAMA_KATEGORI[JML_KATEGORI] =
    {"Pemrograman", "Basis Data", "Jaringan", "Matematika", "Umum"};

struct Tanggal {
    int hari, bulan, tahun;
};
struct Buku {
    string kode;     // format "BK-001"
    string judul;
    string penulis;
    int kategori;    // 0..JML_KATEGORI-1
    int tahun;
    int stok;        // eksemplar tersedia
    int totalDipinjam;
};
struct Anggota {
    string id;       // format "AG-001"
    string nama;
    string prodi;
    int sedangPinjam;// maksimum MAKS_PINJAM
};
struct Transaksi {
    int nomor;
    string idAnggota;
    string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali; // diisi saat buku kembali
    bool selesai;
    int denda;
};

// pembungkus array dinamis: alamat, isi, kapasitas
struct DaftarBuku      { Buku* data;      int n, kapasitas; };
struct DaftarAnggota   { Anggota* data;   int n, kapasitas; };
struct DaftarTransaksi { Transaksi* data; int n, kapasitas; };

// pembesaran kapasitas x2 
template <class T> void perbesar(T*& data, int n, int& kapasitas) {
    T* baru = new T[kapasitas * 2];
    for (int i = 0; i < n; i++) baru[i] = data[i];
    delete[] data;
    data = baru;
    kapasitas *= 2;
}

// util
string keHurufKecil(string s);
bool tanggalValid(const Tanggal& t);
Tanggal tambahHari(Tanggal t, int hari);
bool formatKode(const string& k, const string& awalan);   // "BK-001" / "AG-001"
int bacaAngka(const string& prompt, int lo, int hi);
string bacaTeks(const string& prompt);
Tanggal bacaTanggal(const string& prompt);

// sarah (mahasiswa A)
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

// kesya (mahasiswa B)
void inisialisasi(DaftarAnggota& d, int kapasitasAwal);
void bebaskan(DaftarAnggota& d);
bool tambahAnggota(DaftarAnggota& d, const Anggota& a);
bool ubahAnggota(DaftarAnggota& d, const string& id, const string& nama, const string& prodi);
Anggota* cariAnggota(DaftarAnggota& d, const string& id);
void tampilkanSemuaAnggota(const DaftarAnggota& d);

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal);
void bebaskan(DaftarTransaksi& d);
// alasan, diisi pesan kesalahan bila fungsi mengembalikan false
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl,
                string* alasan = nullptr);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl, string* alasan = nullptr);
void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali, int& hariTelat, int& denda);
int selisihHari(const Tanggal& awal, const Tanggal& akhir);
Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor);
bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kodeBuku);
void tampilkanTransaksi(const DaftarTransaksi& t, bool hanyaAktif);
int totalDendaRekursif(const Transaksi arr[], int n);
int riwayatRekursif(const Transaksi arr[], int n, const string& idAnggota); // mengembalikan jumlah

// laporan
// tahun = 0 berarti semua tahun
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][JML_BULAN], int tahun = 0);
void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[], int tahun = 0);

#endif