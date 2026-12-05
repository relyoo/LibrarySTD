#include "member.h"
#include "book.h"

void createListMember(ListMember &l) {
    l.first = nullptr;
    l.last = nullptr;
}

adrMember allocateMember(infotypeMember data) {
    adrMember P = new ElmMember;
    P->info = data;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void insertLastMember(ListMember &l, adrMember P) {
    if (l.first == nullptr) {
        l.first = P;
        l.last = P;
    } else {
        P->prev = l.last;
        l.last->next = P;
        l.last = P;
    }
}

adrMember findMember(ListMember l, string idMember) {
    adrMember P = l.first;
    adrMember found = nullptr;
    while (P != nullptr && found == nullptr) {
        if (P->info.idMember == idMember) {
            found = P;
        } else {
            P = P->next;
        }
    }
    return found;
}

void updateMember(ListMember &l, string idMember, string namaBaru, string prodiBaru) {
    adrMember P = findMember(l, idMember);
    if (P != nullptr) {
        P->info.nama = namaBaru;
        P->info.prodi = prodiBaru;
    }
}

void deleteMember(ListMember &l, string idMember, adrMember &P) {
    P = findMember(l, idMember);
    if (P != nullptr) {
        if (P == l.first && P == l.last) {
            l.first = nullptr;
            l.last = nullptr;
        } else if (P == l.first) {
            l.first = P->next;
            l.first->prev = nullptr;
            P->next = nullptr;
        } else if (P == l.last) {
            l.last = P->prev;
            l.last->next = nullptr;
            P->prev = nullptr;
        } else {
            P->prev->next = P->next;
            P->next->prev = P->prev;
            P->next = nullptr;
            P->prev = nullptr;
        }
    }
}