#ifndef MEMBER_H
#define MEMBER_H
#include <iostream>
#include <string>

using namespace std;

struct Member {
    string idMember;
    string nama;
    string prodi;
};

typedef Member infotypeMember;
typedef struct ElmMember *adrMember;

struct ElmMember {
    infotypeMember info;
    adrMember next;
    adrMember prev;
};

struct ListMember {
    adrMember first;
    adrMember last;
};

void createListMember(ListMember &l);
adrMember allocateMember(infotypeMember data);

void insertLastMember(ListMember &l, adrMember P);
adrMember findMember(ListMember l, string idMember);
void updateMember(ListMember &l, string idMember, string namaBaru, string prodiBaru);
void deleteMember(ListMember &l, string idMember, adrMember &P);

#endif