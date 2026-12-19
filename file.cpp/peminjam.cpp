#include "../file.h/peminjam.h"

void createListPeminjam(ListPeminjam &LP){
    LP.first = nullptr;
}

adrPeminjam alokasiPeminjam(infotypePeminjam data){
    adrPeminjam P = new elmPeminjam;
    P->info = data;
    P->next = nullptr;
    return P;
}

void tambahPeminjam(ListPeminjam &LP, infotypePeminjam data){
    if (cariPeminjamByID(LP, data.idPeminjam) != nullptr) {
        cout << "Gagal: ID Peminjam sudah terdaftar!" << endl;
        return;
    }
    adrPeminjam P = alokasiPeminjam(data);
    if (LP.first == nullptr) {
        LP.first = P;
    } else {
        adrPeminjam Q = LP.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
    cout << "Data peminjam berhasil ditambahkan!" << endl;
}

adrPeminjam cariPeminjamByID(ListPeminjam LP, string idPeminjam){
    adrPeminjam P = LP.first;
    while (P != nullptr) {
        if (P->info.idPeminjam == idPeminjam) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void hapusPeminjam(ListPeminjam &LP, ListRelasi &LR, string idPeminjam){
    adrPeminjam P = cariPeminjamByID(LP, idPeminjam);
    if (P == nullptr) {
        cout << "Data peminjam tidak ditemukan!" << endl;
        return;
    }

    // hapus semua relasi (anak) milik peminjam ini, stok buku dikembalikan
    adrRelasi prevr = nullptr;
    adrRelasi rsekarang = LR.first;

    while (rsekarang != nullptr) {
        if (rsekarang->parent == P){
            adrRelasi hapus = rsekarang;
            rsekarang->child->info.stok++;
            if (prevr == nullptr) {
                LR.first = rsekarang->next;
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

    // hapus peminjam dari list
    adrPeminjam prev = nullptr;
    adrPeminjam rygini = LP.first;

    while (rygini != nullptr && rygini != P) {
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

void updatePeminjam(ListPeminjam &LP){
    string idPeminjam;

    cout << "===== UPDATE DATA PEMINJAM =====" << endl;
    cout << "Masukan ID Peminjam : ";
    cin >> idPeminjam;

    adrPeminjam P = cariPeminjamByID(LP, idPeminjam);
    if (P == nullptr) {
        cout << "Data peminjam tidak ditemukan!" << endl;
        return;
    }

    cout << "Data Peminjam Sebelumnya :" << endl;
    cout << "ID Peminjam : " << P->info.idPeminjam << endl;
    cout << "Nama Peminjam : " << P->info.nama << endl;
    cout << "No Telp : " << P->info.noTelp << endl;

    cout << "Masukan Data Peminjam Baru :" << endl;
    cin.ignore();
    cout << "Nama Peminjam : ";
    getline(cin, P->info.nama);
    cout << "No Telp : ";
    cin >> P->info.noTelp;
    cout << "Data peminjam berhasil diupdate!" << endl;
}

void tampilPeminjam(ListPeminjam LP){
    if (LP.first == nullptr) {
        cout << "Belum ada yang meminjam!" << endl;
        return;
    }
    adrPeminjam P = LP.first;
    cout << "===== DAFTAR PEMINJAM =====" << endl;
    int nomor = 1;
    while (P != nullptr) {
        cout << "Peminjam ke-" << nomor << endl;
        cout << "-------------------------" << endl;
        cout << "ID Peminjam : " << P->info.idPeminjam << endl;
        cout << "Nama Peminjam : " << P->info.nama << endl;
        cout << "No Telp : " << P->info.noTelp << endl;
        cout << "-------------------------" << endl;
        P = P->next;
        nomor++;
    }
}

void menuPeminjam(ListPeminjam &LP, ListRelasi &LR) {
    int pilihan = 0;

    while (pilihan != 5) {
        cout << "\n*MANAJEMEN DATA PEMINJAM*" << endl;
        cout << "\n--- MENU PEMINJAM ---" << endl;
        cout << "1. Tambah Data Peminjam" << endl;
        cout << "2. Hapus Data Peminjam" << endl;
        cout << "3. Update Data Peminjam" << endl;
        cout << "4. Cari Data Peminjam" << endl;
        cout << "5. Kembali ke Menu Utama" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }

        if (pilihan == 1) {
            infotypePeminjam data;

            cout << "ID Peminjam : ";
            cin >> data.idPeminjam;

            cin.ignore();
            cout << "Nama : ";
            getline(cin, data.nama);

            cout << "No. Telp : ";
            cin >> data.noTelp;

            tambahPeminjam(LP, data);
        }
        else if (pilihan == 2) {
            string id;

            cout << "Masukkan ID Peminjam : ";
            cin >> id;

            hapusPeminjam(LP, LR, id);
        }
        else if (pilihan == 3) {
            updatePeminjam(LP);
        }
        else if (pilihan == 4) {
            string id;

            cout << "Masukkan ID Peminjam: ";
            cin >> id;

            adrPeminjam P = cariPeminjamByID(LP, id);

            if (P != nullptr) {
                cout << "\nData Peminjam Ditemukan!" << endl;
                cout << "ID: " << P->info.idPeminjam << endl;
                cout << "Nama: " << P->info.nama << endl;
                cout << "No. Telepon: " << P->info.noTelp << endl;
            }
            else {
                cout << "Data peminjam tidak ditemukan!" << endl;
            }
        }
        else if (pilihan == 5) {
            cout << "Kembali ke Menu Utama..." << endl;
        }
        else {
            cout << "Pilihan tidak valid!" << endl;
        }
    }
}