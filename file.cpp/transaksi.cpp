#include "transaksi.h"

void pinjambuku(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR){
    string idPeminjam, idBuku;
    cout << "\n===== PINJAM BUKU =====" << endl;
    cout << "Masukkan ID Peminjam: ";
    cin >> idPeminjam;

    adrPeminjam p = caripeminjampakeid(LP, idPeminjam);
    if (p == nullptr) {
        cout << "Data peminjam tidak ditemukan." << endl;
        return;
    }

    adrBuku b = cariBukuByID(LB, idBuku);
    if (b == nullptr) {
        cout << "Data buku tidak ditemukan." << endl;
        return;
    }

    adrRelasi r = LR.first;
    while (r != nullptr) {
        if (r->parent == p && r->child == b) {
            cout << "Peminjam ini sudah meminjam buku ini!!" << endl;
            return;
        }
        r = r->next;
    }

    cout<< "Masukkan tanggal pinjam (format: YYYY-MM-DD): ";
    cin >> tanggal;

    adrRelasi newRelasi = new elmRelasi;
    
    newRelasi->parent = p;
    newRelasi->child = b;
    newRelasi->tanggalPinjam = tanggal;

    newRelasi->next = nullptr;

    if (LR.first == nullptr) {
        LR.first = newRelasi;
    } else {
        adrRelasi last = LR.first;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = newRelasi;
    }

    B->info.stok--;
    B->info.totalPinjam++;

    cout << "\nPeminjaman Buku Berhasil!" << endl;
    cout << "Peminjam : " << p->info.nama << endl;
    cout << "Buku : " << b->info.judul << endl;
    cout << "Tanggal : " << tanggal << endl;
}

void kembalikanbuku(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR){
    string idPeminjam, idBuku;
    cout << "\n===== KEMBALIKAN BUKU =====" << endl;
    cout << "Masukkan ID Peminjam: ";
    cin >> idPeminjam;

    adrPeminjam p = caripeminjampakeid(LP, idPeminjam);
    if (p == nullptr) {
        cout << "Data peminjam tidak ditemukan." << endl;
        return;
    }

    cout << "Masukkan ID Buku: ";
    cin >> idBuku;

    adrBuku b = cariBukuByID(LB, idBuku);
    if (b == nullptr) {
        cout << "Data buku tidak ditemukan." << endl;
        return;
    }

    adrRelasi r = cariRelasi(LR, p, b);
    if (r == nullptr) {
        cout << "Peminjam ini tidak meminjam buku ini." << endl;
        return;
    }

    // Proses pengembalian buku
    B->info.stok++;
    B->info.totalPinjam--;

    // Hapus relasi
    hapusRelasi(LR, r);

    cout << "\nPengembalian Buku Berhasil!" << endl;
    cout << "Peminjam : " << p->info.nama << endl;
    cout << "Buku : " << b->info.judul << endl;
}

void detailltransaksi(ListPeminjam LP, ListBuku LB, ListRelasi LR){
    string idPeminjam;

    cout << "\n===== DETAIL TRANSAKSI =====" << endl;
    cout << "Masukkan ID Peminjam: ";
    cin >> idPeminjam;

    adrPeminjam p = caripeminjampakeid(LP, idPeminjam);
    if (p == nullptr) {
        cout << "Data peminjam tidak ditemukan." << endl;
        return;
    }

    cout << "\nID Peminjam: " << p->info.idPeminjam << endl;
    cout << "Nama : " << p->info.nama << endl;
    cout << "No Telp : " << p->info.noTelp << endl;

    cout << "\nDaftar Buku yang Dipinjam:" << endl;

    adrRelasi r = LR.first;
    int nomor = 1;

    while (r != nullptr) {
        if (r->parent == p) {
            cout << "\nBuku ke-" << nomor << endl;
            cout << "ID Buku : " << r->child->info.idBuku << endl;
            cout << "Judul : " << r->child->info.judul << endl;
            cout << "Penulis : " << r->child->info.penulis << endl;
            cout << "Tanggal Pinjam : " << r->tanggalPinjam << endl;
            nomor++;
        }
        r = r->next;
    }

    if (nomor == 1) {
        cout << "Peminjam ini tidak sedang meminjam buku apapun." << endl;
    }
}

void menutransaksi(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR){
    int pilihan;

    cout << "\n================================" << endl;
    cout << "         MENU TRANSAKSI         " << endl;
    cout << "================================" << endl;
    cout << "1. Pinjam Buku" << endl;
    cout << "2. Kembalikan Buku" << endl;
    cout << "3. Detail Transaksi" << endl;
    cout << "4. Keluar" << endl;
    cout << "Pilih menu: ";
    cin >> pilihan;

    if (pilihan == 1) {
        pinjambuku(LP, LB, LR);
    } else if (pilihan == 2) {
        kembalikanbuku(LP, LB, LR);
    } else if (pilihan == 3) {
        detailltransaksi(LP, LB, LR);
    } else if (pilihan == 4) {
        cout << "Kembali ke Menu Utama..." << endl;
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}