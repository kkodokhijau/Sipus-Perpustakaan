#include <iostream>
#include <iomanip>
#include "sipus.h"

void inisialisasi(DaftarTransaksi& d, int kapasitasAwal) {
    if (kapasitasAwal < 1) kapasitasAwal = 1;
    d.data = new Transaksi[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

void bebaskan(DaftarTransaksi& d) {
    delete[] d.data;
    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

static bool gagal(string* alasan, const string& pesan) {
    if (alasan != nullptr) *alasan = pesan;
    return false;
}

// F3: satu operasi mengubah buku, anggota, dan transaksi lewat pointer
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                const string& idAg, const string& kodeBk, const Tanggal& tgl, string* alasan) {
    Anggota* ang = cariAnggota(a, idAg);
    Buku* buku = cariKode(b, kodeBk);
    if (ang == nullptr) return gagal(alasan, "Anggota tidak ditemukan.");
    if (buku == nullptr) return gagal(alasan, "Buku tidak ditemukan.");
    if (buku->stok <= 0) return gagal(alasan, "Stok buku habis.");
    if (ang->sedangPinjam >= MAKS_PINJAM) return gagal(alasan, "Anggota sudah meminjam batas maksimum buku.");

    buku->stok--;
    buku->totalDipinjam++;
    ang->sedangPinjam++;
    if (t.n == t.kapasitas) perbesar(t.data, t.n, t.kapasitas);
    t.data[t.n++] = {t.n + 1, idAg, kodeBk, tgl, {0, 0, 0}, false, 0};
    return true;
}

// F4: hariTelat dan denda 
void hitungDenda(const Tanggal& pinjam, const Tanggal& kembali, int& hariTelat, int& denda) {
    int lama = selisihHari(pinjam, kembali);
    hariTelat = (lama > LAMA_PINJAM) ? lama - LAMA_PINJAM : 0;
    denda = hariTelat * DENDA_HARIAN;
}

Transaksi* cariTransaksi(DaftarTransaksi& t, int nomor) {
    for (int i = 0; i < t.n; i++)
        if (t.data[i].nomor == nomor) return &t.data[i];
    return nullptr;
}

bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a,
                    int nomor, const Tanggal& tgl, string* alasan) {
    Transaksi* x = cariTransaksi(t, nomor);
    if (x == nullptr) return gagal(alasan, "Nomor transaksi tidak ditemukan.");
    if (x->selesai) return gagal(alasan, "Buku pada transaksi ini sudah dikembalikan.");
    if (selisihHari(x->tglPinjam, tgl) < 0) return gagal(alasan, "Tanggal kembali sebelum tanggal pinjam.");

    int hariTelat;
    hitungDenda(x->tglPinjam, tgl, hariTelat, x->denda);
    x->tglKembali = tgl;
    x->selesai = true;
    Buku* buku = cariKode(b, x->kodeBuku);
    Anggota* ang = cariAnggota(a, x->idAnggota);
    if (buku != nullptr) buku->stok++;
    if (ang != nullptr) ang->sedangPinjam--;
    return true;
}

bool bukuSedangDipinjam(const DaftarTransaksi& t, const string& kodeBuku) {
    for (int i = 0; i < t.n; i++)
        if (t.data[i].kodeBuku == kodeBuku && !t.data[i].selesai) return true;
    return false;
}

static string teksTanggal(const Tanggal& t) {
    return to_string(t.hari) + "/" + to_string(t.bulan) + "/" + to_string(t.tahun);
}

void tampilkanTransaksi(const DaftarTransaksi& t, bool hanyaAktif) {
    cout << left << setw(5) << "No" << setw(8) << "Anggota" << setw(8) << "Buku"
         << setw(12) << "Pinjam" << setw(12) << "Kembali" << "Denda\n";
    int tampil = 0;
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        if (hanyaAktif && x.selesai) continue;
        cout << left << setw(5) << x.nomor << setw(8) << x.idAnggota << setw(8) << x.kodeBuku;
        cout << setw(12) << teksTanggal(x.tglPinjam);
        if (x.selesai) cout << setw(12) << teksTanggal(x.tglKembali) << "Rp" << x.denda;
        else cout << "(belum kembali)";
        cout << "\n";
        tampil++;
    }
    if (tampil == 0) cout << "(tidak ada data)\n";
}

// F8: rekursif. Total n elemen = denda elemen terakhir + total (n-1) elemen sisanya
int totalDendaRekursif(const Transaksi arr[], int n) {
    if (n == 0) return 0;                                  // basis
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}

// F8: rekursif. Cetak (n-1) elemen pertama dulu, baru elemen ke-n -> urut lama ke baru
int riwayatRekursif(const Transaksi arr[], int n, const string& idAnggota) {
    if (n == 0) return 0;                                  // basis
    int jumlah = riwayatRekursif(arr, n - 1, idAnggota);
    const Transaksi& x = arr[n - 1];
    if (x.idAnggota != idAnggota) return jumlah;
    cout << "#" << x.nomor << "  " << x.kodeBuku << "  pinjam ";
    cout << teksTanggal(x.tglPinjam);
    if (x.selesai) cout << "  kembali " << teksTanggal(x.tglKembali) << "  denda Rp" << x.denda << "\n";
    else cout << "  (belum kembali)\n";
    return jumlah + 1;
}

// F7: array 2D rekap[kategori][bulan]
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b, int rekap[][JML_BULAN], int tahun) {
    for (int k = 0; k < JML_KATEGORI; k++)
        for (int m = 0; m < JML_BULAN; m++) rekap[k][m] = 0;
    for (int i = 0; i < t.n; i++) {
        const Transaksi& x = t.data[i];
        if (tahun != 0 && x.tglPinjam.tahun != tahun) continue;
        for (int j = 0; j < b.n; j++)                      // cari kategori buku
            if (b.data[j].kode == x.kodeBuku) {
                rekap[b.data[j].kategori][x.tglPinjam.bulan - 1]++;
                break;
            }
    }
}

void tampilRekap(const int rekap[][JML_BULAN], const string namaKategori[], int tahun) {
    const char* bln[JML_BULAN] = {"Jan", "Feb", "Mar", "Apr", "Mei", "Jun",
                                  "Jul", "Agu", "Sep", "Okt", "Nov", "Des"};
    if (tahun == 0) cout << "REKAP PEMINJAMAN (SEMUA TAHUN)\n";
    else cout << "REKAP PEMINJAMAN " << tahun << "\n";
    cout << left << setw(13) << "Kategori";
    for (int m = 0; m < JML_BULAN; m++) cout << right << setw(5) << bln[m];
    cout << right << setw(7) << "Total" << "\n";

    int totalKolom[JML_BULAN] = {0}, totalBaris[JML_KATEGORI] = {0};
    int semua = 0, terbanyak = 0;
    for (int k = 0; k < JML_KATEGORI; k++) {
        cout << left << setw(13) << namaKategori[k];
        for (int m = 0; m < JML_BULAN; m++) {
            cout << right << setw(5) << rekap[k][m];
            totalBaris[k] += rekap[k][m];
            totalKolom[m] += rekap[k][m];
        }
        cout << right << setw(7) << totalBaris[k] << "\n";
        semua += totalBaris[k];
        if (totalBaris[k] > terbanyak) terbanyak = totalBaris[k];
    }
    cout << left << setw(13) << "Total";
    for (int m = 0; m < JML_BULAN; m++) cout << right << setw(5) << totalKolom[m];
    cout << right << setw(7) << semua << "\n";

    if (terbanyak == 0) { cout << ">> Belum ada peminjaman.\n"; return; }
    cout << ">> Kategori terpopuler:";
    for (int k = 0; k < JML_KATEGORI; k++)                 // bila seri, tampilkan semua
        if (totalBaris[k] == terbanyak) cout << " " << namaKategori[k];
    cout << "\n";
}