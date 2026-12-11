#include "file.h/book.h"

void createListPeminjam(ListPeminjam &LP) {
    LP.first = NULL;
}

void createListRelasi(ListRelasi &LR) {
    LR.first = NULL;
}

adrPeminjam cariPeminjamByID(ListPeminjam LP, string idPeminjam) {
    adrPeminjam P = LP.first;
    while (P != NULL) {
        if (P->info.idPeminjam == idPeminjam) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

bool isBukuSedangDipinjam(ListRelasi LR, adrBuku B) {
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->child == B) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void menuPeminjam(ListPeminjam &LP, ListRelasi &LR) {
    cout << "\nMenu Peminjam menunggu file dari anggota kelompok.\n";
}

void menuTransaksi(ListPeminjam &LP, ListBuku &LB, ListRelasi &LR) {
    cout << "\nMenu Transaksi menunggu file dari anggota kelompok.\n";
}

void menuLaporan(ListPeminjam LP, ListBuku LB, ListRelasi LR) {
    cout << "\nMenu Laporan menunggu penggabungan dengan laporan.cpp.\n";
}

int main() {
    ListPeminjam LP;
    ListBuku LB;
    ListRelasi LR;

    createListPeminjam(LP);
    createListBuku(LB);
    createListRelasi(LR);

    int pilihan = -1;
    char yakin;
    bool selesai = false;

    while (!selesai) {
        cout << "\n=========================================\n";
        cout << "   SISTEM PERPUSTAKAAN (MLL N to M)\n";
        cout << "=========================================\n";
        cout << "1. Manajemen Data Peminjam (Parent)\n";
        cout << "2. Manajemen Data Buku (Child)\n";
        cout << "3. Manajemen Transaksi Peminjaman (Relasi)\n";
        cout << "4. Laporan / Tampilan Data\n";
        cout << "5. Keluar\n";
        cout << "=========================================\n";
        cout << "Pilih menu (1-5): ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                menuPeminjam(LP, LR);
                break;
            case 2:
                menuBuku(LB, LR);
                break;
            case 3:
                menuTransaksi(LP, LB, LR);
                break;
            case 4:
                menuLaporan(LP, LB, LR);
                break;
            case 5:
            case 0:
                cout << "\n*KONFIRMASI KELUAR*\n";
                cout << "Apakah Anda yakin ingin keluar? (y/n): ";
                cin >> yakin;
                if (yakin == 'y' || yakin == 'Y') {
                    selesai = true;
                    cout << "Program selesai. Terima kasih.\n";
                }
                break;
            default:
                cout << "Menu tidak tersedia. Masukkan angka 1 sampai 5.\n";
                break;
        }
    }

    return 0;
}