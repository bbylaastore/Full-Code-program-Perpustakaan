#ifndef ANGGOTA_H
#define ANGGOTA_H

#include "Pengguna.h"

class Anggota : public Pengguna {
private:
    string kategori;

public:
    Anggota(string id, string nama, string kategori)
        : Pengguna(id, nama), kategori(kategori) {}

    string getKategori() const {
        return kategori;
    }

    void tampilkanInformasi() const override {
        cout << "\n=== INFORMASI ANGGOTA ===\n";
        cout << "ID       : " << id << endl;
        cout << "Nama     : " << nama << endl;
        cout << "Kategori : " << kategori << endl;
    }
};

#endif
