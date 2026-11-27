#include "member.h"
#include "book.h"

void createListBook(ListBook &l)
{
    l.first = nullptr;
}

adrBook allocateBook(infotypeBook data)
{
    adrBook P = new ElmBook;
    P->info = data;
    P->next = nullptr;
    return P;
}

void insertFirstBook(ListBook &l, adrBook P)
{
    if (l.first == nullptr)
    {
        l.first = P;
    }
    else
    {
        P->next = l.first;
        l.first = P;
    }
}

adrBook findBook(ListBook l, int idBuku)
{
    adrBook P = l.first;
    adrBook found = nullptr;
    while (P != nullptr && found == nullptr)
    {
        if (P->info.idBuku == idBuku)
        {
            found = P;
        }
        else
        {
            P = P->next;
        }
    }
    return found;
}

void updateBook(ListBook &l, int idBuku, string judulBaru, string penulisBaru, int stokBaru)
{
    adrBook P = findBook(l, idBuku);
    if (P != nullptr)
    {
        P->info.judul = judulBaru;
        P->info.penulis = penulisBaru;
        P->info.stok = stokBaru;
    }
}

void deleteBook(ListBook &l, int idBuku, adrBook &P)
{
    P = findBook(l, idBuku);
    if (P != nullptr)
    {
        if (P == l.first)
        {
            l.first = P->next;
            P->next = nullptr;
        }
        else
        {
            adrBook prec = l.first;
            while (prec->next != P)
            {
                prec = prec->next;
            }
            prec->next = P->next;
            P->next = nullptr;
        }
    }
}