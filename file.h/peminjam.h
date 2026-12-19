#ifndef PEMINJAM_H
#define PEMINJAM_H

#include "book.h"   

void createListPeminjam(ListPeminjam &LP);
adrPeminjam alokasiPeminjam(infotypePeminjam data);
void tambahPeminjam(ListPeminjam &LP, infotypePeminjam data);
adrPeminjam cariPeminjamByID(ListPeminjam LP, string idPeminjam);
void hapusPeminjam(ListPeminjam &LP, ListRelasi &LR, string idPeminjam);
void updatePeminjam(ListPeminjam &LP);
void tampilPeminjam(ListPeminjam LP);
void menuPeminjam(ListPeminjam &LP, ListRelasi &LR);

#endif