#ifndef PEMINJAM_H
#define PEMINJAM_H

#include <iostream>
#include <string>

using namespace std;

struct infopeminjam {
    string idpeminjam;
    string namapeminjam;
    string nopeminjam;
};

typedef struct elmpeminjam *adrpeminjam;

struct elmpeminjam {
    infopeminjam info;
    adrpeminjam next;
};

struct listpeminjam {
    adrpeminjam first;
};

void createlistpeminjam(listpeminjam &LP);
adrpeminjam alokasipeminjam(infopeminjam data);
void tambahpeminjam(listpeminjam &LP, infopeminjam data);
adrpeminjam caripeminjampakeid(listpeminjam LP, string idpeminjam);
void hapuspeminjam(listpeminjam &LP, string idpeminjam);
void updatepeminjam(listpeminjam &LP, string idpeminjam);
void tampilpeminjam(listpeminjam LP);
void menupeminjam(listpeminjam &LP, ListRelasi &LR);

#endif