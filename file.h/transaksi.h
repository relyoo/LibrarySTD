#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "peminjam.h"
#include "book.h"
#include <iostream>

using namespace std;

adrRelasi cariRelasi(ListRelasi LR, adrPeminjam p, adrBuku b);
void hapusRelasi(ListRelasi &LR, adrRelasi r);

void pinjamBuku(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR);
void kembalikanBuku(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR);
void detailTransaksi(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR);
void menuTransaksi(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR);

#endif