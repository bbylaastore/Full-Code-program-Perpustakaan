#ifndef ADMIN_H
#define ADMIN_H

#include "Pengguna.h"

class Admin : public Pengguna {
public:
    Admin(string id, string nama)
        : Pengguna(id, nama) {}

    void tampilkanInformasi() const override {
        cout << "\n=== INFORMASI ADMIN ===\n";
        cout << "ID        : " << id << endl;
        cout << "Nama      : " << nama << endl;
        cout << "Hak Akses : Mengelola Perpustakaan\n";
    }
};

#endif
