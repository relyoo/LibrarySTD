#ifndef LAPORAN_H
#define LAPORAN_H

#include "book.h"
#include <iostream>
using namespace std;

int hitungBukuDipinjam(ListRelasi LR, adrPeminjam p);
int hitungPeminjamBuku(ListRelasi LR, adrBuku q);
int hitungTotalTransaksi(ListRelasi LR);
void tampilPeminjamDanBuku(ListPeminjam L, ListRelasi LR);
void tampilBukuDanPeminjam(ListPeminjam L, ListBuku LB, ListRelasi LR);
void tampilBukuAktif(ListBuku LB, ListRelasi LR);
void tampilBukuTerbanyak(ListBuku LB);
void menuLaporan(ListPeminjam L, ListBuku LB, ListRelasi LR);

#endif