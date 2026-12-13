#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "peminjam.h"
#include "book.h"
#include <iostream>

using namespace std;

void pinjambuku(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR);
void kembalikanbuku(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR);
void detailltransaksi(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR);
void menutransaksi(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR);

#endif