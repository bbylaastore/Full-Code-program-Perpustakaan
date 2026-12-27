#ifndef BUKU_H
#define BUKU_H

#include <iostream>
#include <string>

using namespace std;

class Buku {
private:
    string isbn;
    string judul;
    string pengarang;
    string kategori;
    int stok;

public:
    Buku(string isbn, string judul, string pengarang,
         string kategori, int stok)
        : isbn(isbn), judul(judul),
          pengarang(pengarang), kategori(kategori),
          stok(stok) {}

    string getIsbn() const {
        return isbn;
    }

    string getJudul() const {
        return judul;
    }

    string getPengarang() const {
        return pengarang;
    }

    string getKategori() const {
        return kategori;
    }

    int getStok() const {
        return stok;
    }

    void setJudul(string judul) {
        this->judul = judul;
    }

    void setPengarang(string pengarang) {
        this->pengarang = pengarang;
    }

    void setKategori(string kategori) {
        this->kategori = kategori;
    }

    void setStok(int stok) {
        if (stok >= 0) {
            this->stok = stok;
        }
    }

    void tampilkanBuku() const {
        cout << "\nISBN      : " << isbn;
        cout << "\nJudul     : " << judul;
        cout << "\nPengarang : " << pengarang;
        cout << "\nKategori  : " << kategori;
        cout << "\nStok      : " << stok;
        cout << "\n------------------------------\n";
    }
};

#endif
