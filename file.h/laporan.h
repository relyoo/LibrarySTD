#ifndef LAPORAN_H
#define LAPORAN_H
#include <iostream>
using namespace std;

int hitungBukuDipinjam(adrPeminjam p);
int hitungPeminjamBuku(ListPeminjam L, adrBuku q);
int hitungTotalTransaksi(ListPeminjam L);
void tampilPeminjamDanBuku(ListPeminjam L);
void tampilBukuDanPeminjam(ListPeminjam L, ListBuku LB);
void tampilBukuAktif(ListPeminjam L, ListBuku LB);
void menuLaporan(ListPeminjam L, ListBuku LB);

#endif