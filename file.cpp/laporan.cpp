#include "../file.h/laporan.h"

// jumlah buku yang sedang dipinjam oleh peminjam p
int hitungBukuDipinjam(ListRelasi LR, adrPeminjam p) {
    int jumlah = 0;
    adrRelasi r = LR.first;
    while (r != nullptr) {
        if (r->parent == p) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}

// jumlah peminjam yang sedang meminjam buku q
int hitungPeminjamBuku(ListRelasi LR, adrBuku q) {
    int jumlah = 0;
    adrRelasi r = LR.first;
    while (r != nullptr) {
        if (r->child == q) {
            jumlah++;
        }
        r = r->next;
    }
    return jumlah;
}

int hitungTotalTransaksi(ListRelasi LR) {
    int total = 0;
    adrRelasi r = LR.first;
    while (r != nullptr) {
        total++;
        r = r->next;
    }
    return total;
}

void tampilPeminjamDanBuku(ListPeminjam L, ListRelasi LR) {
    cout << endl;
    cout << "=================================================" << endl;
    cout << "      LAPORAN PEMINJAM & BUKU YANG DIPINJAM      " << endl;
    cout << "=================================================" << endl;

    if (L.first == nullptr) {
        cout << "Belum ada data peminjam." << endl;
        return;
    }

    int no = 1;
    adrPeminjam p = L.first;
    while (p != nullptr) {
        cout << no << ". " << p->info.nama << " (ID: " << p->info.idPeminjam << ")" << endl;

        int i = 1;
        adrRelasi r = LR.first;
        while (r != nullptr) {
            if (r->parent == p) {
                cout << "   " << i << ". " << r->child->info.judul
                     << " (" << r->child->info.idBuku << ")"
                     << " - dipinjam " << r->tanggalPinjam << endl;
                i++;
            }
            r = r->next;
        }
        if (i == 1) {
            cout << "   - Tidak sedang meminjam buku" << endl;
        }
        cout << "   Total: " << hitungBukuDipinjam(LR, p) << " buku" << endl;
        cout << "-------------------------------------------------" << endl;

        no++;
        p = p->next;
    }
    cout << "Total peminjam  : " << no - 1 << endl;
    cout << "Total transaksi : " << hitungTotalTransaksi(LR) << endl;
}

void tampilBukuDanPeminjam(ListPeminjam L, ListBuku LB, ListRelasi LR) {
    cout << endl;
    cout << "=================================================" << endl;
    cout << "     LAPORAN BUKU & SIAPA SAJA YANG MEMINJAM     " << endl;
    cout << "=================================================" << endl;

    if (LB.first == nullptr) {
        cout << "Belum ada data buku." << endl;
        return;
    }

    int no = 1;
    adrBuku q = LB.first;
    while (q != nullptr) {
        cout << no << ". " << q->info.judul << " (" << q->info.idBuku << ")" << endl;
        cout << "   Penulis: " << q->info.penulis << " | Stok: " << q->info.stok << endl;

        int i = 0;
        adrRelasi r = LR.first;
        while (r != nullptr) {
            if (r->child == q) {
                i++;
                cout << "   " << i << ". " << r->parent->info.nama
                     << " (ID: " << r->parent->info.idPeminjam << ")"
                     << " - dipinjam " << r->tanggalPinjam << endl;
            }
            r = r->next;
        }

        if (i == 0) {
            cout << "   - Belum ada yang meminjam" << endl;
        } else {
            cout << "   Dipinjam oleh: " << i << " orang" << endl;
        }
        cout << "-------------------------------------------------" << endl;

        no++;
        q = q->next;
    }
}

void tampilBukuAktif(ListBuku LB, ListRelasi LR) {
    cout << endl;
    cout << "=================================================" << endl;
    cout << "        DAFTAR BUKU YANG SEDANG DIPINJAM         " << endl;
    cout << "=================================================" << endl;

    int no = 0;
    adrBuku q = LB.first;
    while (q != nullptr) {
        int jumlah = hitungPeminjamBuku(LR, q);
        if (jumlah > 0) {
            no++;
            cout << no << ". " << q->info.judul << " (" << q->info.idBuku << ")"
                 << " - " << jumlah << " peminjam" << endl;
        }
        q = q->next;
    }

    if (no == 0) {
        cout << "Tidak ada buku yang sedang dipinjam." << endl;
    }
    cout << "-------------------------------------------------" << endl;
    cout << "Total buku aktif dipinjam: " << no << endl;
}

// mencari buku paling banyak dipinjam memakai BST (kunci: totalPinjam)
void tampilBukuTerbanyak(ListBuku LB) {
    cout << endl;
    cout << "=================================================" << endl;
    cout << "      BUKU PALING BANYAK DIPINJAM (BST)          " << endl;
    cout << "=================================================" << endl;

    if (LB.first == nullptr) {
        cout << "Data buku masih kosong." << endl;
        return;
    }

    adrBST root = nullptr;
    adrBuku P = LB.first;
    while (P != nullptr) {
        insertBSTPopuler(root, P->info);
        P = P->next;
    }

    adrBST terbanyak = cariTerbanyakBST(root);
    if (terbanyak->info.totalPinjam == 0) {
        cout << "Belum ada transaksi peminjaman." << endl;
    } else {
        cout << "Terbanyak: " << terbanyak->info.judul << " ("
             << terbanyak->info.idBuku << ") - dipinjam "
             << terbanyak->info.totalPinjam << " kali" << endl;
        cout << "\nPeringkat semua buku:" << endl;
        int nomor = 1;
        tampilPopulerBST(root, nomor);
    }
    hapusTreeBST(root);
}

void menuLaporan(ListPeminjam L, ListBuku LB, ListRelasi LR) {
    string pilih;
    do {
        cout << "\n*LAPORAN / TAMPILAN DATA*" << endl;
        cout << "\n--- MENU LAPORAN ---" << endl;
        cout << "1. Tampil Semua Peminjam & Buku yang Dipinjam" << endl;
        cout << "2. Tampil Semua Buku & Siapa Saja yang Meminjam" << endl;
        cout << "3. Tampil Daftar Buku yang Sedang Dipinjam (Aktif)" << endl;
        cout << "4. Cari Buku Paling Banyak Dipinjam (BST)" << endl;
        cout << "5. Kembali ke Menu Utama" << endl;
        cout << "Pilih menu: ";
        cin >> pilih;

        if (pilih == "1") {
            tampilPeminjamDanBuku(L, LR);
        } else if (pilih == "2") {
            tampilBukuDanPeminjam(L, LB, LR);
        } else if (pilih == "3") {
            tampilBukuAktif(LB, LR);
        } else if (pilih == "4") {
            tampilBukuTerbanyak(LB);
        } else if (pilih == "5") {
            cout << "Kembali ke menu utama..." << endl;
        } else {
            cout << "Pilihan tidak valid, coba lagi." << endl;
        }
    } while (pilih != "5");
}