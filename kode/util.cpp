#include <iostream>
#include <sstream>
#include <cstdlib>
#include "sipus.h"

string keHurufKecil(string s) {
    for (char& c : s) c = tolower((unsigned char)c);
    return s;
}

static int hariDalamBulan(int b, int y) {
    int h[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool kabisat = (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    return (b == 2 && kabisat) ? 29 : h[b - 1];
}

bool tanggalValid(const Tanggal& t) {
    if (t.tahun < 1900 || t.tahun > 2100 || t.bulan < 1 || t.bulan > 12 || t.hari < 1)
        return false;
    return t.hari <= hariDalamBulan(t.bulan, t.tahun);
}

Tanggal tambahHari(Tanggal t, int hari) {
    for (int i = 0; i < hari; i++) {
        t.hari++;
        if (t.hari > hariDalamBulan(t.bulan, t.tahun)) {
            t.hari = 1;
            t.bulan++;
            if (t.bulan > 12) { t.bulan = 1; t.tahun++; }
        }
    }
    return t;
}

// mengubah tanggal menjadi "nomor hari" sehingga selisih tinggal dikurangkan
static int nomorHari(const Tanggal& t) {
    int y = t.tahun, m = t.bulan;
    if (m < 3) { y--; m += 12; }
    return 365 * y + y / 4 - y / 100 + y / 400 + (153 * (m - 3) + 2) / 5 + t.hari;
}
int selisihHari(const Tanggal& awal, const Tanggal& akhir) {
    return nomorHari(akhir) - nomorHari(awal);
}

bool formatKode(const string& k, const string& awalan) {
    if (k.size() != 6 || k.substr(0, 3) != awalan) return false;
    for (int i = 3; i < 6; i++)
        if (!isdigit((unsigned char)k[i])) return false;
    return true;
}

static string bacaBaris(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) { cout << "\nInput habis, program berhenti.\n"; exit(0); }
    return s;
}

int bacaAngka(const string& prompt, int lo, int hi) {
    while (true) {
        istringstream in(bacaBaris(prompt));
        int x; char sisa;
        if ((in >> x) && !(in >> sisa) && x >= lo && x <= hi) return x;
        cout << "Masukan tidak valid. Isi angka " << lo << " - " << hi << ".\n";
    }
}

string bacaTeks(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt);
        if (!s.empty()) return s;
        cout << "Tidak boleh kosong.\n";
    }
}

Tanggal bacaTanggal(const string& prompt) {
    while (true) {
        string s = bacaBaris(prompt + "(hari bulan tahun, mis. 3 11 2026): ");
        for (char& c : s) if (c == '/') c = ' ';
        istringstream in(s);
        Tanggal t; char sisa;
        if ((in >> t.hari >> t.bulan >> t.tahun) && !(in >> sisa) && tanggalValid(t)) return t;
        cout << "Tanggal tidak valid.\n";
    }
}