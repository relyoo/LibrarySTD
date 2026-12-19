#include "file.h/book.h"
#include "file.h/peminjam.h"
#include "file.h/transaksi.h"
#include "file.h/laporan.h"

void createListRelasi(ListRelasi &LR) {
    LR.first = NULL;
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
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            pilihan = -1;
        }

        if (pilihan == 1) {
            menuPeminjam(LP, LR);
        } else if (pilihan == 2) {
            menuBuku(LB, LR);
        } else if (pilihan == 3) {
            menuTransaksi(LP, LB, LR);
        } else if (pilihan == 4) {
            menuLaporan(LP, LB, LR);
        } else if (pilihan == 5) {
            cout << "\n*KONFIRMASI KELUAR*\n";
            cout << "Apakah Anda yakin ingin keluar dari program? (Y/N): ";
            cin >> yakin;
            if (yakin == 'y' || yakin == 'Y') {
                selesai = true;
                cout << "Program selesai. Terima kasih.\n";
            }
        } else {
            cout << "Menu tidak tersedia. Masukkan angka 1 sampai 5.\n";
        }
    }

    return 0;
}