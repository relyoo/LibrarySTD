#include "../file.h/book.h"

void createListBuku(ListBuku &LB) {
    LB.first = nullptr;
    LB.last = nullptr;
}

adrBuku alokasiBuku(infotypeBuku data) {
    adrBuku P = new elmBuku;
    P->info = data;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void tambahBuku(ListBuku &LB, infotypeBuku data) {
    if (cariBukuByID(LB, data.idBuku) != nullptr) {
        cout << "Gagal: ID Buku sudah terdaftar.\n";
        return;
    }
    adrBuku P = alokasiBuku(data);
    if (LB.first == nullptr) {
        LB.first = P;
        LB.last = P;
    } else {
        P->prev = LB.last;
        LB.last->next = P;
        LB.last = P;
    }
    cout << "Data buku berhasil ditambahkan.\n";
}

adrBuku cariBukuByID(ListBuku LB, string idBuku) {
    adrBuku P = LB.first;
    while (P != nullptr) {
        if (P->info.idBuku == idBuku) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

bool updateBuku(ListBuku &LB, string idBuku) {
    adrBuku P = cariBukuByID(LB, idBuku);
    if (P == nullptr) {
        return false;
    }
    cin.ignore();
    cout << "Judul baru (" << P->info.judul << "): ";
    getline(cin, P->info.judul);
    cout << "Penulis baru (" << P->info.penulis << "): ";
    getline(cin, P->info.penulis);
    cout << "Stok baru (" << P->info.stok << "): ";
    cin >> P->info.stok;
    return true;
}

bool hapusBuku(ListBuku &LB, ListRelasi LR, string idBuku) {
    adrBuku P = cariBukuByID(LB, idBuku);
    if (P == nullptr) {
        cout << "Buku tidak ditemukan.\n";
        return false;
    }
    if (isBukuSedangDipinjam(LR, P)) {
        cout << "Gagal menghapus: Buku masih dalam status dipinjam.\n";
        return false;
    }

    if (P == LB.first && P == LB.last) {
        LB.first = nullptr;
        LB.last = nullptr;
    } else if (P == LB.first) {
        LB.first = P->next;
        LB.first->prev = nullptr;
    } else if (P == LB.last) {
        LB.last = P->prev;
        LB.last->next = nullptr;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    delete P;
    cout << "Data buku berhasil dihapus.\n";
    return true;
}

void tampilSemuaBuku(ListBuku LB) {
    if (LB.first == nullptr) {
        cout << "Belum ada data buku.\n";
        return;
    }
    adrBuku P = LB.first;
    int no = 1;
    cout << "\n--- DAFTAR SEMUA BUKU ---\n";
    while (P != nullptr) {
        cout << no++ << ". [" << P->info.idBuku << "] "
             << P->info.judul << " - " << P->info.penulis
             << " | Stok: " << P->info.stok
             << " | Total Dipinjam: " << P->info.totalPinjam << "x\n";
        P = P->next;
    }
}

adrBST alokasiBST(infotypeBuku data) {
    adrBST node = new nodeBST;
    node->info = data;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

void insertBSTJudul(adrBST &root, infotypeBuku data) {
    if (root == nullptr) {
        root = alokasiBST(data);
    } else if (data.judul < root->info.judul) {
        insertBSTJudul(root->left, data);
    } else {
        insertBSTJudul(root->right, data);
    }
}

adrBST searchBSTJudul(adrBST root, string judul) {
    if (root == nullptr || root->info.judul == judul) {
        return root;
    }
    if (judul < root->info.judul) {
        return searchBSTJudul(root->left, judul);
    }
    return searchBSTJudul(root->right, judul);
}

void insertBSTPopuler(adrBST &root, infotypeBuku data) {
    if (root == nullptr) {
        root = alokasiBST(data);
    } else if (data.totalPinjam < root->info.totalPinjam) {
        insertBSTPopuler(root->left, data);
    } else if (data.totalPinjam > root->info.totalPinjam) {
        insertBSTPopuler(root->right, data);
    } else {
        if (data.idBuku < root->info.idBuku) {
            insertBSTPopuler(root->left, data);
        } else {
            insertBSTPopuler(root->right, data);
        }
    }
}

void tampilPopulerBST(adrBST root, int &nomor) {
    if (root != nullptr) {
        tampilPopulerBST(root->right, nomor);
        cout << nomor++ << ". " << root->info.judul
             << " (" << root->info.idBuku << ") - Dipinjam "
             << root->info.totalPinjam << " kali | Sisa Stok: "
             << root->info.stok << "\n";
        tampilPopulerBST(root->left, nomor);
    }
}

void hapusTreeBST(adrBST &root) {
    if (root != nullptr) {
        hapusTreeBST(root->left);
        hapusTreeBST(root->right);
        delete root;
        root = nullptr;
    }
}

void menuBuku(ListBuku &LB, ListRelasi LR) {
    int pilih = 0;
    while (pilih != 6) {
        cout << "\n*MANAJEMEN DATA BUKU*\n";
        cout << "--- MENU BUKU ---\n";
        cout << "1. Tambah Data Buku\n";
        cout << "2. Hapus Data Buku\n";
        cout << "3. Update Data Buku\n";
        cout << "4. Cari Data Buku (BST & ID)\n";
        cout << "5. Rekomendasi Buku Terpopuler (BST)\n";
        cout << "6. Kembali ke Menu Utama\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        if (pilih == 1) {
            infotypeBuku data;
            cout << "ID Buku: ";
            cin >> data.idBuku;
            cin.ignore();
            cout << "Judul Buku: ";
            getline(cin, data.judul);
            cout << "Penulis: ";
            getline(cin, data.penulis);
            cout << "Jumlah Stok: ";
            cin >> data.stok;
            data.totalPinjam = 0;
            tambahBuku(LB, data);
        } else if (pilih == 2) {
            string id;
            cout << "Masukkan ID Buku yang akan dihapus: ";
            cin >> id;
            hapusBuku(LB, LR, id);
        } else if (pilih == 3) {
            string id;
            cout << "Masukkan ID Buku yang akan diupdate: ";
            cin >> id;
            if (updateBuku(LB, id)) {
                cout << "Data buku berhasil diperbarui.\n";
            } else {
                cout << "ID Buku tidak ditemukan.\n";
            }
        } else if (pilih == 4) {
            int metode;
            cout << "Cari berdasarkan: 1. ID Buku | 2. Judul Buku (BST): ";
            cin >> metode;
            if (metode == 1) {
                string id;
                cout << "Masukkan ID Buku: ";
                cin >> id;
                adrBuku hasil = cariBukuByID(LB, id);
                if (hasil != nullptr) {
                    cout << "Ditemukan: " << hasil->info.judul
                         << " | Penulis: " << hasil->info.penulis
                         << " | Stok: " << hasil->info.stok
                         << " | Total Dipinjam: " << hasil->info.totalPinjam << "x\n";
                } else {
                    cout << "Buku tidak ditemukan.\n";
                }
            } else if (metode == 2) {
                adrBST rootJudul = nullptr;
                adrBuku P = LB.first;
                while (P != nullptr) {
                    insertBSTJudul(rootJudul, P->info);
                    P = P->next;
                }
                string judulCari;
                cin.ignore();
                cout << "Masukkan Judul Buku persis: ";
                getline(cin, judulCari);
                adrBST ketemu = searchBSTJudul(rootJudul, judulCari);
                if (ketemu != nullptr) {
                    cout << "Ditemukan via BST: [" << ketemu->info.idBuku << "] "
                         << ketemu->info.judul << " - " << ketemu->info.penulis
                         << " | Stok: " << ketemu->info.stok << "\n";
                } else {
                    cout << "Judul buku tidak ditemukan di BST.\n";
                }
                hapusTreeBST(rootJudul);
            }
        } else if (pilih == 5) {
            if (LB.first == nullptr) {
                cout << "Data buku masih kosong.\n";
            } else {
                adrBST rootPopuler = nullptr;
                adrBuku P = LB.first;
                while (P != nullptr) {
                    insertBSTPopuler(rootPopuler, P->info);
                    P = P->next;
                }
                int nomor = 1;
                cout << "\n--- REKOMENDASI BUKU TERPOPULER (BST) ---\n";
                tampilPopulerBST(rootPopuler, nomor);
                hapusTreeBST(rootPopuler);
            }
        } else if (pilih == 6) {
            cout << "Kembali ke Menu Utama...\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }
}