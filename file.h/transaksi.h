#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "peminjam.h"
#include "book.h"
#include <iostream>

using namespace std;

void pinjambuku(ListPeminjam &L, ListBuku &LB);
void kembalikanbuku(ListPeminjam &L, ListBuku &LB);
void detailltransaksi(ListPeminjam L, ListBuku LB);

#endif