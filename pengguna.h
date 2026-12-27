#ifndef PENGGUNA_H
#define PENGGUNA_H

#include <iostream>
#include <string>

using namespace std;

class Pengguna {
protected:
    string id;
    string nama;

public:
    Pengguna(string id, string nama)
        : id(id), nama(nama) {}

    string getId() const {
        return id;
    }

    string getNama() const {
        return nama;
    }

    virtual void tampilkanInformasi() const = 0;

    virtual ~Pengguna() = default;
};

#endif
