#include "laporan.h"

int hitungBukuDipinjam(adrPeminjam p) {
    int jumlah = 0;
    adrRelasi r = p->firstRelasi;
    while (r != nullptr) {
        jumlah++;
        r = r->next;
    }
    return jumlah;
}

int hitungPeminjamBuku(ListPeminjam L, adrBuku q) {
    int jumlah = 0;
    adrPeminjam p = L.first;
    while (p != nullptr) {
        adrRelasi r = p->firstRelasi;
        while (r != nullptr) {
            if (r->buku == q) {
                jumlah++;
            }
            r = r->next;
        }
        
        p = p->next;
    }
    return jumlah;
}

int hitungTotalTransaksi(ListPeminjam L) {
    int total = 0;
    adrPeminjam p = L.first;
    while (p != nullptr) {
        total = total + hitungBukuDipinjam(p);
        p = p->next;
    }
    return total;
}

void tampilPeminjamDanBuku(ListPeminjam L) {
    cout << endl;
    cout << "=================================================" << endl;
    cout << "      LAPORAN PEMINJAM & BUKU YANG DIPINJAM      " << endl;
    cout << "=================================================" << endl;

    if (isEmptyPeminjam(L)) {
        cout << "Belum ada data peminjam." << endl;
        return;
    }

    int no = 1;
    adrPeminjam p = L.first;
    while (p != nullptr) {
        cout << no << ". " << p->info.nama << " (ID: " << p->info.id << ")" << endl;

        if (isEmptyRelasi(p)) {
            cout << "   - Tidak sedang meminjam buku" << endl;
        } else {
            int i = 1;
            adrRelasi r = p->firstRelasi;
            while (r != nullptr) {
                cout << "   " << i << ". " << r->buku->info.judul
                     << " (" << r->buku->info.kode << ")"
                     << " - dipinjam " << r->tglPinjam << endl;
                i++;
                r = r->next;
            }
        }
        cout << "   Total: " << hitungBukuDipinjam(p) << " buku" << endl;
        cout << "-------------------------------------------------" << endl;

        no++;
        p = p->next;
    }
    cout << "Total peminjam  : " << no - 1 << endl;
    cout << "Total transaksi : " << hitungTotalTransaksi(L) << endl;
}

void tampilBukuDanPeminjam(ListPeminjam L, ListBuku LB) {
    cout << endl;
    cout << "=================================================" << endl;
    cout << "     LAPORAN BUKU & SIAPA SAJA YANG MEMINJAM     " << endl;
    cout << "=================================================" << endl;

    if (isEmptyBuku(LB)) {
        cout << "Belum ada data buku." << endl;
        return;
    }

    int no = 1;
    adrBuku q = LB.first;
    while (q != nullptr) {
        cout << no << ". " << q->info.judul << " (" << q->info.kode << ")" << endl;
        cout << "   Penulis: " << q->info.penulis << ", " << q->info.tahun << endl;

        int i = 0;
        adrPeminjam p = L.first;
        while (p != nullptr) {
            adrRelasi r = searchRelasi(p, q->info.kode);
            if (r != nullptr) {
                i++;
                cout << "   " << i << ". " << p->info.nama
                     << " (ID: " << p->info.id << ")"
                     << " - dipinjam " << r->tglPinjam << endl;
            }
            p = p->next;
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

void tampilBukuAktif(ListPeminjam L, ListBuku LB) {
    cout << endl;
    cout << "=================================================" << endl;
    cout << "        DAFTAR BUKU YANG SEDANG DIPINJAM         " << endl;
    cout << "=================================================" << endl;

    int no = 0;
    adrBuku q = LB.first;
    while (q != nullptr) {
        int jumlah = hitungPeminjamBuku(L, q);
        if (jumlah > 0) {
            no++;
            cout << no << ". " << q->info.judul << " (" << q->info.kode << ")"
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

void menuLaporan(ListPeminjam L, ListBuku LB) {
    string pilih;  
    do {
        cout << endl;
        cout << "--- MENU LAPORAN ---" << endl;
        cout << "1. Tampil Semua Peminjam & Buku yang Dipinjam" << endl;
        cout << "2. Tampil Semua Buku & Siapa Saja yang Meminjam" << endl;
        cout << "3. Tampil Daftar Buku yang Sedang Dipinjam (Aktif)" << endl;
        cout << "4. Kembali ke Menu Utama" << endl;
        cout << "Pilih menu: ";
        cin >> pilih;

        if (pilih == "1") {
            tampilPeminjamDanBuku(L);
        } else if (pilih == "2") {
            tampilBukuDanPeminjam(L, LB);
        } else if (pilih == "3") {
            tampilBukuAktif(L, LB);
        } else if (pilih == "4") {
            cout << "Kembali ke menu utama..." << endl;
        } else {
            cout << "Pilihan tidak valid, coba lagi." << endl;
        }
    } while (pilih != "4");
}