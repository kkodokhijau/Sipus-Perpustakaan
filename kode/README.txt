SiPus - Sistem Peminjaman Perpustakaan Mini (Tugas Besar PSD)
Kelompok : 12
Anggota 1: Sarah Nafila Hawwa
NIM : 260530911100
Anggota 2: Ni Kadek Kesya Putri
NIM : 260530911089
Repositori: https://github.com/snafila71-tech/Sipus-Perpustakaan.git

Kompilasi program utama:
  g++ -std=c++17 -Wall -o sipus main.cpp buku.cpp anggota.cpp transaksi.cpp util.cpp
Kompilasi pengujian:
  g++ -std=c++17 -Wall -o uji uji.cpp buku.cpp anggota.cpp transaksi.cpp util.cpp
Dengan AddressSanitizer (tambahkan -fsanitize=address, mis.):
  g++ -std=c++17 -Wall -fsanitize=address -o sipus_asan main.cpp buku.cpp anggota.cpp transaksi.cpp util.cpp
  g++ -std=c++17 -Wall -fsanitize=address -o uji_asan uji.cpp buku.cpp anggota.cpp transaksi.cpp util.cpp