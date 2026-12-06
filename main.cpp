#include <iostream>
#include "sipus.h"

static void cetakTanggal(const Tanggal& t) {
    cout << t.hari << "/" << t.bulan << "/" << t.tahun;
}

// membaca data buku  untuk tambah dan ubah
static Buku bacaBuku(const string& kode) {
    Buku x;
    x.kode = kode;
    x.judul = bacaTeks("Judul: ");
    x.penulis = bacaTeks("Penulis: ");
    for (int i = 0; i < JML_KATEGORI; i++) cout << i << "=" << NAMA_KATEGORI[i] << "  ";
    x.kategori = bacaAngka("\nKategori: ", 0, JML_KATEGORI - 1);
    x.tahun = bacaAngka("Tahun terbit: ", 1000, 2100);
    x.stok = bacaAngka("Stok: ", 0, 1000);
    x.totalDipinjam = 0;
    return x;
}

static void menuBuku(DaftarBuku& b, const DaftarTransaksi& t) {
    int p;
    do {
        cout << "\n--- KELOLA BUKU ---\n1. Tambah  2. Ubah  3. Hapus  0. Kembali\n";
        p = bacaAngka("Pilihan: ", 0, 3);
        if (p == 1) {
            string kode = bacaTeks("Kode buku (BK-001): ");
            Buku x = bacaBuku(kode);
            cout << (tambahBuku(b, x) ? ">> Buku ditambahkan.\n"
                                      : ">> Gagal: kode salah format atau sudah dipakai.\n");
        } else if (p == 2) {
            string kode = bacaTeks("Kode buku yang diubah: ");
            if (cariKode(b, kode) == nullptr) { cout << ">> Buku tidak ditemukan.\n"; continue; }
            Buku x = bacaBuku(kode);
            cout << (ubahBuku(b, kode, x) ? ">> Buku diubah.\n" : ">> Gagal mengubah.\n");
        } else if (p == 3) {
            string kode = bacaTeks("Kode buku yang dihapus: ");
            if (bukuSedangDipinjam(t, kode)) cout << ">> Ditolak: buku masih dipinjam.\n";
            else cout << (hapusBuku(b, kode) ? ">> Buku dihapus.\n" : ">> Buku tidak ditemukan.\n");
        }
    } while (p != 0);
}

static void menuAnggota(DaftarAnggota& a) {
    int p;
    do {
        cout << "\n--- KELOLA ANGGOTA ---\n1. Tambah  2. Ubah  3. Tampil  0. Kembali\n";
        p = bacaAngka("Pilihan: ", 0, 3);
        if (p == 1) {
            Anggota x;
            x.id = bacaTeks("ID anggota (AG-001): ");
            x.nama = bacaTeks("Nama: ");
            x.prodi = bacaTeks("Prodi: ");
            x.sedangPinjam = 0;
            cout << (tambahAnggota(a, x) ? ">> Anggota ditambahkan.\n"
                                         : ">> Gagal: ID salah format atau sudah dipakai.\n");
        } else if (p == 2) {
            string id = bacaTeks("ID anggota yang diubah: ");
            if (cariAnggota(a, id) == nullptr) { cout << ">> Anggota tidak ditemukan.\n"; continue; }
            string nama = bacaTeks("Nama baru: ");
            string prodi = bacaTeks("Prodi baru: ");
            ubahAnggota(a, id, nama, prodi);
            cout << ">> Anggota diubah.\n";
        } else if (p == 3) tampilkanSemuaAnggota(a);
    } while (p != 0);
}

static void menuDaftarBuku(DaftarBuku& b) {
    int u = bacaAngka("Urutkan: 0.Tanpa urut 1.Kode 2.Judul 3.Terbanyak dipinjam: ", 0, 3);
    if (u == 1) urutkanKode(b);
    else if (u == 2) urutkanJudul(b);
    else if (u == 3) urutkanDipinjam(b);
    tampilkanSemuaBuku(b);
}

static void menuCari(DaftarBuku& b) {
    int p = bacaAngka("Cari berdasarkan 1.Potongan judul 2.Kode: ", 1, 2);
    if (p == 1) {
        if (cariJudul(b, bacaTeks("Potongan judul: ")) == 0) cout << ">> Tidak ada judul yang cocok.\n";
    } else {
        urutkanKode(b);                                    // syarat binary search: data terurut
        string kode = bacaTeks("Kode buku: ");
        int i = binarySearchKode(b.data, 0, b.n - 1, kode);
        if (i < 0) cout << ">> Kode tidak ditemukan.\n";
        else cout << ">> Ditemukan: " << b.data[i].judul << " (stok " << b.data[i].stok << ")\n";
    }
}

static void menuPinjam(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    string id = bacaTeks("ID anggota : ");
    string kode = bacaTeks("Kode buku  : ");
    Tanggal tgl = bacaTanggal("Tanggal     ");
    string alasan;
    if (pinjamBuku(t, b, a, id, kode, tgl, &alasan)) {
        cout << ">> Berhasil. Nomor transaksi: " << t.data[t.n - 1].nomor << "\n>> Batas kembali: ";
        cetakTanggal(tambahHari(tgl, LAMA_PINJAM));
        cout << " (" << LAMA_PINJAM << " hari)\n";
    } else cout << ">> Gagal: " << alasan << "\n";
}

static void menuKembali(DaftarTransaksi& t, DaftarBuku& b, DaftarAnggota& a) {
    cout << "Peminjaman yang belum dikembalikan:\n";
    tampilkanTransaksi(t, true);
    int nomor = bacaAngka("Nomor transaksi: ", 1, 1000000);
    Tanggal tgl = bacaTanggal("Tanggal kembali ");
    string alasan;
    if (kembalikanBuku(t, b, a, nomor, tgl, &alasan)) {
        int denda = cariTransaksi(t, nomor)->denda;
        cout << ">> Berhasil dikembalikan. Terlambat " << denda / DENDA_HARIAN
             << " hari, denda Rp" << denda << "\n";
    } else cout << ">> Gagal: " << alasan << "\n";
}

static void menuLaporan(DaftarTransaksi& t, const DaftarBuku& b, DaftarAnggota& a) {
    int p;
    do {
        cout << "\n--- LAPORAN ---\n1. Rekap kategori x bulan  2. Total denda  3. Riwayat anggota  4. Semua transaksi  0. Kembali\n";
        p = bacaAngka("Pilihan: ", 0, 4);
        if (p == 1) {
            int rekap[JML_KATEGORI][JML_BULAN];
            int tahun = bacaAngka("Tahun (0 = semua tahun): ", 0, 2100);
            isiRekap(t, b, rekap, tahun);
            tampilRekap(rekap, NAMA_KATEGORI, tahun);
        } else if (p == 2) {
            cout << ">> Total denda seluruh transaksi: Rp" << totalDendaRekursif(t.data, t.n) << "\n";
        } else if (p == 3) {
            string id = bacaTeks("ID anggota: ");
            Anggota* x = cariAnggota(a, id);
            if (x == nullptr) { cout << ">> Anggota tidak ditemukan.\n"; continue; }
            cout << "Riwayat " << x->nama << ":\n";
            if (riwayatRekursif(t.data, t.n, id) == 0) cout << "(belum ada transaksi)\n";
        } else if (p == 4) tampilkanTransaksi(t, false);
    } while (p != 0);
}

static void isiContoh(DaftarBuku& b, DaftarAnggota& a) {
    tambahBuku(b, {"BK-001", "Dasar Pemrograman C++", "Budi", 0, 2023, 3, 0});
    tambahBuku(b, {"BK-002", "Struktur Data", "Sari", 0, 2024, 2, 0});
    tambahBuku(b, {"BK-003", "Basis Data Relasional", "Andi", 1, 2022, 1, 0});
    tambahBuku(b, {"BK-004", "Jaringan Komputer", "Rina", 2, 2021, 2, 0});
    tambahBuku(b, {"BK-005", "Kalkulus Dasar", "Dewi", 3, 2020, 4, 0});
    tambahAnggota(a, {"AG-001", "Ani", "Informatika", 0});
    tambahAnggota(a, {"AG-002", "Budi", "Sistem Informasi", 0});
    cout << ">> Data contoh dimasukkan (5 buku, 2 anggota).\n";
}

int main() {
    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;
    inisialisasi(buku, 4);          // kapasitas awal kecil agar pembesaran teruji
    inisialisasi(anggota, 4);
    inisialisasi(transaksi, 4);

    int pilihan;
    do {
        cout << "\n===== SiPus: Perpustakaan Mini =====\n"
             << "1. Kelola Buku       5. Kembalikan Buku\n"
             << "2. Kelola Anggota    6. Cari Buku\n"
             << "3. Daftar Buku       7. Laporan Bulanan\n"
             << "4. Pinjam Buku       8. Isi data contoh (demo)\n"
             << "0. Keluar\n";
        pilihan = bacaAngka("Pilihan: ", 0, 8);
        switch (pilihan) {
            case 1: menuBuku(buku, transaksi); break;
            case 2: menuAnggota(anggota); break;
            case 3: menuDaftarBuku(buku); break;
            case 4: menuPinjam(transaksi, buku, anggota); break;
            case 5: menuKembali(transaksi, buku, anggota); break;
            case 6: menuCari(buku); break;
            case 7: menuLaporan(transaksi, buku, anggota); break;
            case 8: isiContoh(buku, anggota); break;
        }
    } while (pilihan != 0);

    bebaskan(buku);                 
    bebaskan(anggota);
    bebaskan(transaksi);
    cout << "Sampai jumpa.\n";
    return 0;
}