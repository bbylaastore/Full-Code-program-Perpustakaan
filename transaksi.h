#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include <iostream>
#include <string>
#include <memory>
#include <ctime>
#include <chrono>

#include "Buku.h"
#include "Anggota.h"

using namespace std;
using namespace chrono;

class Transaksi {
private:
    string idTransaksi;
    shared_ptr<Buku> buku;
    shared_ptr<Anggota> anggota;

    system_clock::time_point tanggalPinjam;
    system_clock::time_point batasKembali;
    system_clock::time_point tanggalDikembalikan;

    bool sudahKembali;
    long long denda;

    static constexpr int BATAS_PINJAM = 7;
    static constexpr int DENDA_PER_HARI = 1000;

    string formatTanggal(system_clock::time_point waktu) const {
        time_t waktuSekarang = system_clock::to_time_t(waktu);
        tm tanggal{};

#ifdef _WIN32
        localtime_s(&tanggal, &waktuSekarang);
#else
        localtime_r(&waktuSekarang, &tanggal);
#endif

        char buffer[30];
        strftime(buffer, sizeof(buffer), "%d-%m-%Y", &tanggal);

        return string(buffer);
    }

public:
    Transaksi(string id, shared_ptr<Buku> buku,
              shared_ptr<Anggota> anggota)
        : idTransaksi(id), buku(buku), anggota(anggota),
          tanggalPinjam(system_clock::now()),
          batasKembali(tanggalPinjam + hours(24 * BATAS_PINJAM)),
          sudahKembali(false), denda(0) {}

    string getIdTransaksi() const {
        return idTransaksi;
    }

    shared_ptr<Anggota> getAnggota() const {
        return anggota;
    }

    shared_ptr<Buku> getBuku() const {
        return buku;
    }

    bool isSudahKembali() const {
        return sudahKembali;
    }

    void kembalikanBuku() {
        if (sudahKembali) {
            cout << "Buku sudah dikembalikan sebelumnya!\n";
            return;
        }

        tanggalDikembalikan = system_clock::now();

        long long selisihDetik = duration_cast<seconds>(
            tanggalDikembalikan - batasKembali
        ).count();

        long long terlambat = 0;

        if (selisihDetik > 0) {
            terlambat = (selisihDetik + 86399) / 86400;
        }

        denda = terlambat * DENDA_PER_HARI;
        sudahKembali = true;

        buku->setStok(buku->getStok() + 1);

        cout << "\nBuku berhasil dikembalikan!\n";
        cout << "Tanggal kembali : "
             << formatTanggal(tanggalDikembalikan) << endl;
        cout << "Terlambat       : " << terlambat << " hari\n";
        cout << "Total denda     : Rp" << denda << endl;
    }

    void tampilkanTransaksi() const {
        cout << "\n================================\n";
        cout << "ID Transaksi   : " << idTransaksi << endl;
        cout << "Nama Anggota   : " << anggota->getNama()
             << " (" << anggota->getId() << ")" << endl;
        cout << "Judul Buku     : " << buku->getJudul() << endl;
        cout << "Tanggal Pinjam : "
             << formatTanggal(tanggalPinjam) << endl;
        cout << "Batas Kembali  : "
             << formatTanggal(batasKembali) << endl;

        if (sudahKembali) {
            cout << "Tanggal Kembali: "
                 << formatTanggal(tanggalDikembalikan) << endl;
        } else {
            cout << "Tanggal Kembali: Belum dikembalikan\n";
        }

        cout << "Status         : "
             << (sudahKembali ? "Sudah Kembali" : "Dipinjam")
             << endl;
        cout << "Denda          : Rp" << denda << endl;
        cout << "================================\n";
    }
};

#endif
