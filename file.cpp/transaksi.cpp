#include "../file.h/transaksi.h"

// mencari relasi antara peminjam p dan buku b
adrRelasi cariRelasi(ListRelasi LR, adrPeminjam p, adrBuku b){
    adrRelasi r = LR.first;
    while (r != nullptr) {
        if (r->parent == p && r->child == b) {
            return r;
        }
        r = r->next;
    }
    return nullptr;
}

// menghapus relasi r dari list relasi
void hapusRelasi(ListRelasi &LR, adrRelasi r){
    if (LR.first == nullptr || r == nullptr) {
        return;
    }
    if (LR.first == r) {
        LR.first = r->next;
    } else {
        adrRelasi prev = LR.first;
        while (prev->next != nullptr && prev->next != r) {
            prev = prev->next;
        }
        if (prev->next == nullptr) {
            return;
        }
        prev->next = r->next;
    }
    delete r;
}

void pinjamBuku(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR){
    string idPeminjam, idBuku, tanggal;
    cout << "\n===== PINJAM BUKU =====" << endl;
    cout << "Masukkan ID Peminjam: ";
    cin >> idPeminjam;

    adrPeminjam p = cariPeminjamByID(LP, idPeminjam);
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

    if (b->info.stok <= 0) {
        cout << "Stok buku habis, buku tidak bisa dipinjam." << endl;
        return;
    }

    if (cariRelasi(LR, p, b) != nullptr) {
        cout << "Peminjam ini sudah meminjam buku ini!!" << endl;
        return;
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

    b->info.stok--;
    b->info.totalPinjam++;

    cout << "\nPeminjaman Buku Berhasil!" << endl;
    cout << "Peminjam : " << p->info.nama << endl;
    cout << "Buku : " << b->info.judul << endl;
    cout << "Tanggal : " << tanggal << endl;
}

void kembalikanBuku(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR){
    string idPeminjam, idBuku;
    cout << "\n===== KEMBALIKAN BUKU =====" << endl;
    cout << "Masukkan ID Peminjam: ";
    cin >> idPeminjam;

    adrPeminjam p = cariPeminjamByID(LP, idPeminjam);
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
    // (totalPinjam tidak dikurangi: itu riwayat untuk BST buku terpopuler)
    b->info.stok++;

    // Hapus relasi
    hapusRelasi(LR, r);

    cout << "\nPengembalian Buku Berhasil!" << endl;
    cout << "Peminjam : " << p->info.nama << endl;
    cout << "Buku : " << b->info.judul << endl;
}

void detailTransaksi(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR){
    string idPeminjam;

    cout << "\n===== DETAIL TRANSAKSI =====" << endl;
    cout << "Masukkan ID Peminjam: ";
    cin >> idPeminjam;

    adrPeminjam p = cariPeminjamByID(LP, idPeminjam);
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

void menuTransaksi(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR){
    int pilihan = 0;

    while (pilihan != 4) {
        cout << "\n*MANAJEMEN TRANSAKSI PEMINJAMAN*" << endl;
        cout << "\n--- MENU TRANSAKSI ---" << endl;
        cout << "1. Pinjam Buku (Tambah Relasi)" << endl;
        cout << "2. Kembalikan Buku (Hapus Relasi)" << endl;
        cout << "3. Lihat Detail Transaksi (Cari Relasi)" << endl;
        cout << "4. Kembali ke Menu Utama" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }

        if (pilihan == 1) {
            pinjamBuku(LP, LB, LR);
        } else if (pilihan == 2) {
            kembalikanBuku(LP, LB, LR);
        } else if (pilihan == 3) {
            detailTransaksi(LP, LB, LR);
        } else if (pilihan == 4) {
            cout << "Kembali ke Menu Utama..." << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}  