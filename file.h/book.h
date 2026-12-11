#ifndef BOOK_H_INCLUDED
#define BOOK_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct infotypeBuku {
    string idBuku;
    string judul;
    string penulis;
    int stok;
    int totalPinjam;
};

typedef struct elmBuku *adrBuku;
struct elmBuku {
    infotypeBuku info;
    adrBuku next;
    adrBuku prev;
};

struct ListBuku {
    adrBuku first;
    adrBuku last;
};

struct infotypePeminjam {
    string idPeminjam;
    string nama;
    string noTelp;
};

typedef struct elmPeminjam *adrPeminjam;
struct elmPeminjam {
    infotypePeminjam info;
    adrPeminjam next;
};

struct ListPeminjam {
    adrPeminjam first;
};

typedef struct elmRelasi *adrRelasi;
struct elmRelasi {
    adrPeminjam parent;
    adrBuku child;
    string tanggalPinjam;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

typedef struct nodeBST *adrBST;
struct nodeBST {
    infotypeBuku info;
    adrBST left;
    adrBST right;
};

void createListBuku(ListBuku &LB);
adrBuku alokasiBuku(infotypeBuku data);
void tambahBuku(ListBuku &LB, infotypeBuku data);
adrBuku cariBukuByID(ListBuku LB, string idBuku);
bool updateBuku(ListBuku &LB, string idBuku);
bool hapusBuku(ListBuku &LB, ListRelasi LR, string idBuku);
void tampilSemuaBuku(ListBuku LB);

adrBST alokasiBST(infotypeBuku data);
void insertBSTJudul(adrBST &root, infotypeBuku data);
adrBST searchBSTJudul(adrBST root, string judul);
void insertBSTPopuler(adrBST &root, infotypeBuku data);
void tampilPopulerBST(adrBST root, int &nomor);
void hapusTreeBST(adrBST &root);

void menuBuku(ListBuku &LB, ListRelasi LR);

void createListPeminjam(ListPeminjam &LP);
void createListRelasi(ListRelasi &LR);
adrPeminjam cariPeminjamByID(ListPeminjam LP, string idPeminjam);
bool isBukuSedangDipinjam(ListRelasi LR, adrBuku B);
void menuPeminjam(ListPeminjam &LP, ListRelasi &LR);
void menuTransaksi(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR);
void menuLaporan(ListPeminjam LP, ListBuku LB, ListRelasi LR);

#endif