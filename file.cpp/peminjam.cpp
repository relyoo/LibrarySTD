#include "peminjam.h"
#include "book.h"

void createlistpeminjam(listpeminjam &LP){
    LP.first = nullptr;
}

adrpeminjam alokasipeminjam(infopeminjam data){
    adrpeminjam P = new elmpeminjam;
    P->info = data;
    P->next = nullptr;
    return P;
}
void tambahpeminjam(listpeminjam &LP, infopeminjam data){
    adrpeminjam P = alokasipeminjam(data);
    if (LP.first == nullptr) {
        LP.first = P;
    } else {
        adrpeminjam Q = LP.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrpeminjam caripeminjampakeid(listpeminjam LP, string idpeminjam){
    adrpeminjam P = LP.first;
    while (P != nullptr) {
        if (P->info.id == idpeminjam) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void hapuspeminjam(listpeminjam &LP, string idpeminjam){
    adrpeminjam P = caripeminjampakeid(LP, idpeminjam);
    if (P == nullptr) {
        cout << "Data peminjam tidak diemukan!" << endl;
        return;
    }

    adrRelasi prevr = nullptr;
    adrRelasi rsekarang = LP.first;

    while (rsekarang !=nullptr) {
        if (rsekarang->parent == P){
            adrRelasi hapus = rsekarang;
            if (prevr == nullptr) {
                LP.first = rsekarang->next;
            } else {
                prevr->next = rsekarang->next;
            }
            rsekarang = rsekarang->next;
            delete hapus;
        } else {
            prevr = rsekarang;
            rsekarang = rsekarang->next;
        }
    }

    adrpeminjam prev = nullptr;
    adrpeminjam rygini  = LP.first;

    whle(rygini != nullptr && rygini != P) {
        prev = rygini;
        rygini = rygini->next;
    }

    if (prev == nullptr) {
        LP.first = rygini->next;
    } else {
        prev->next = rygini->next;
    }

    delete rygini;
    cout << "Data peminjam berhasil dihapus!" << endl;
}
void updatepeminjam(listpeminjam &LP, string idpeminjam){
    string idpeminjam;

    cout << "===== UPDATE DATA PEMINJAM =====" << endl;
    cout << "Masukan ID Peminjam : ";
    cin >> idpeminjam;

    adrpeminjam P = caripeminjampakeid(LP, idpeminjam);
    if (P == nullptr) {
        cout << "Data peminjam tidak ditemukan!" << endl;
        return;
    }

    cout << "Data Peminjam Sebelumnya :" << endl;
    cout << "ID Peminjam : " << P->info.idpeminjam << endl;
    cout << "Nama Peminjam : " << P->info.namapeminjam << endl;
    cout << "No Telp : " << P->info.nopeminjam << endl;

    cout << "Masukan Data Peminjam Baru :" << endl;
    cout << "Nama Peminjam : ";
    cin >> P->info.namapeminjam;
    cout << "No Telp : ";
    cin >> P->info.nopeminjam;
    cout << "Data peminjam berhasil diupdate!" << endl;
}
void tampilpeminjam(listpeminjam LP){
    if (LP.first == nullptr) {
        cout << "Belum ada yang meminjam!" << endl;
        return;
    }
    adrpeminjam P = LP.first;
    cout << "===== DAFTAR PEMINJAM =====" << endl;
    int nomor = 1;
    while (P != nullptr) {
        couy << "Peminjam ke-" << nomor << endl;
        cout << "-------------------------" << endl;
        cout << "ID Peminjam : " << P->info.idpeminjam << endl;
        cout << "Nama Peminjam : " << P->info.namapeminjam << endl;
        cout << "No Telp : " << P->info.nopeminjam << endl;
        cout << "-------------------------" << endl;
        P = P->next;
        nomor++;
    }
}
void menupeminjam(listpeminjam &LP, ListRelasi &LR){
    
void menupeminjam(listpeminjam &LP, listrelasi &LR) {
    int pilihan;

    cout << "\n===== MANAJEMEN DATA PEMINJAM =====" << endl;
    cout << "1. Tambah Data Peminjam" << endl;
    cout << "2. Hapus Data Peminjam" << endl;
    cout << "3. Update Data Peminjam" << endl;
    cout << "4. Cari Data Peminjam" << endl;
    cout << "5. Tampilkan Semua Peminjam" << endl;
    cout << "6. Kembali ke Menu Utama" << endl;
    cout << "Pilih menu: ";
    cin >> pilihan;

    if (pilihan == 1) {
        infopeminjam data;

        cout << "ID Peminjam : ";
        cin >> data.idpeminjam;

        cout << "Nama : ";
        cin >> data.nama;

        cout << "No. Telp : ";
        cin >> data.notelp;

        tambahpeminjam(LP, data);
        cout << "Data peminjam berhasil ditambahkan!" << endl;
    }
    else if (pilihan == 2) {
        string id;

        cout << "Masukkan ID Peminjam : ";
        cin >> id;

        hapuspeminjam(LP, LR, id);
    }
    else if (pilihan == 3) {
        updatepeminjam(LP);
    }
    else if (pilihan == 4) {
        string id;

        cout << "Masukkan ID Peminjam: ";
        cin >> id;

        adrpeminjam P = caripeminjambyid(LP, id);

        if (P != nullptr) {
            cout << "\nData Peminjam Ditemukan!" << endl;
            cout << "ID: " << P->info.idpeminjam << endl;
            cout << "Nama: " << P->info.nama << endl;
            cout << "No. Telepon: " << P->info.notelp << endl;
        }
        else {
            cout << "Data peminjam tidak ditemukan!" << endl;
        }
    }
    else if (pilihan == 5) {
        tampilpeminjam(LP);
    }
    else if (pilihan == 6) {
        cout << "Kembali ke menu utama" << endl;
    }
    else {
        cout << "Pilihan tidak valid!" << endl;
    }
}

}