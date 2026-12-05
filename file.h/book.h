#ifndef MEMBER_H
#define MEMBER_H
#include <iostream>
#include <string>

using namespace std;

struct Book {
    int idBuku;
    string judul;
    string penulis;
    int stok;
};

typedef Book infotypeBook;
typedef struct ElmBook *adrBook;

struct ElmBook {
    infotypeBook info;
    adrBook next;
};

struct ListBook {
    adrBook first;
};

void createListBook(ListBook &l);
adrBook allocateBook(infotypeBook data);

void insertFirstBook(ListBook &l, adrBook P);
adrBook findBook(ListBook l, int idBuku);
void updateBook(ListBook &l, int idBuku, string judulBaru, string penulisBaru, int stokBaru);
void deleteBook(ListBook &l, int idBuku, adrBook &P);

#endif