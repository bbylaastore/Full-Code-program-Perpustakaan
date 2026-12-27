#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <cctype>

using namespace std;
using namespace chrono;

// ==========================================
// 1. FUNGSI BANTU (HELPER)
// ==========================================

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

string toLowerStr(string str) {
    transform(str.begin(), str.end(), str.begin(),
        [](unsigned char c) { return tolower(c); });
    return str;
}

string inputTeksWajib(const string& prompt) {
    string hasil;
    while (true) {
        cout << prompt;
        getline(cin, hasil);
        hasil = trim(hasil);
        if (!hasil.empty()) {
            return hasil;
        }
        cout << "Input tidak boleh kosong! Silakan coba lagi.\n";
    }
}

// ==========================================
// 2. CLASS PENGGUNA (ABSTRACTION)
// ==========================================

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

// ==========================================
// 3. CLASS ADMIN (INHERITANCE)
// ==========================================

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

// ==========================================
// 4. CLASS ANGGOTA (INHERITANCE)
// ==========================================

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

// ==========================================
// 5. CLASS BUKU (ENCAPSULATION)
// ==========================================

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

// ==========================================
// 6. CLASS TRANSAKSI
// ==========================================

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
#if defined(_WIN32) || defined(_WIN64)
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

        // Pembulatan ke atas: telat 1 detik pun dihitung 1 hari keterlambatan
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
        cout << "Terlambat       : "
             << terlambat << " hari\n";
        cout << "Total denda     : Rp"
             << denda << endl;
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

// ==========================================
// 7. CLASS PERPUSTAKAAN
// ==========================================

class Perpustakaan {
private:
    vector<shared_ptr<Buku>> daftarBuku;
    vector<shared_ptr<Anggota>> daftarAnggota;
    vector<shared_ptr<Transaksi>> daftarTransaksi;

public:
    Perpustakaan() {
        // DATA AWAL BUKU
        daftarBuku.push_back(make_shared<Buku>(
            "978001", "Pemrograman C++",
            "Andi", "Teknologi", 5));

        daftarBuku.push_back(make_shared<Buku>(
            "978002", "Struktur Data",
            "Budi", "Informatika", 3));

        daftarBuku.push_back(make_shared<Buku>(
            "978003", "Basis Data",
            "Sinta", "Teknologi", 4));

        // DATA AWAL ANGGOTA
        daftarAnggota.push_back(make_shared<Anggota>(
            "A001", "Astrid", "Mahasiswa"));
    }

    // MENCARI BUKU BERDASARKAN ISBN (Case-Insensitive)
    shared_ptr<Buku> cariBuku(const string& isbn) const {
        string target = toLowerStr(trim(isbn));
        for (const auto& buku : daftarBuku) {
            if (toLowerStr(buku->getIsbn()) == target) {
                return buku;
            }
        }
        return nullptr;
    }

    // MENCARI ANGGOTA BERDASARKAN ID (Case-Insensitive)
    shared_ptr<Anggota> cariAnggota(const string& id) const {
        string target = toLowerStr(trim(id));
        for (const auto& anggota : daftarAnggota) {
            if (toLowerStr(anggota->getId()) == target) {
                return anggota;
            }
        }
        return nullptr;
    }

    // CREATE BUKU
    void tambahBuku() {
        cout << "\n=== TAMBAH BUKU ===\n";

        string isbn = inputTeksWajib("ISBN      : ");
        if (cariBuku(isbn) != nullptr) {
            cout << "ISBN sudah terdaftar!\n";
            return;
        }

        string judul = inputTeksWajib("Judul     : ");
        string pengarang = inputTeksWajib("Pengarang : ");
        string kategori = inputTeksWajib("Kategori  : ");

        int stok;
        cout << "Stok      : ";
        if (!(cin >> stok) || stok < 0) {
            cout << "Stok tidak valid! Harus berupa angka >= 0.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        daftarBuku.push_back(make_shared<Buku>(
            isbn, judul, pengarang, kategori, stok));

        cout << "Buku berhasil ditambahkan!\n";
    }

    // READ BUKU
    void tampilkanBuku() const {
        cout << "\n========== DAFTAR BUKU ==========\n";

        if (daftarBuku.empty()) {
            cout << "Belum ada data buku.\n";
            return;
        }

        for (const auto& buku : daftarBuku) {
            buku->tampilkanBuku();
        }
    }

    // UPDATE BUKU
    void ubahBuku() {
        cout << "\n=== UBAH DATA BUKU ===\n";
        string isbn = inputTeksWajib("Masukkan ISBN buku: ");

        auto buku = cariBuku(isbn);
        if (buku == nullptr) {
            cout << "Buku tidak ditemukan!\n";
            return;
        }

        string judul = inputTeksWajib("Judul baru     : ");
        string pengarang = inputTeksWajib("Pengarang baru : ");
        string kategori = inputTeksWajib("Kategori baru  : ");

        int stok;
        cout << "Stok baru      : ";
        if (!(cin >> stok) || stok < 0) {
            cout << "Stok tidak valid! Harus berupa angka >= 0.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        buku->setJudul(judul);
        buku->setPengarang(pengarang);
        buku->setKategori(kategori);
        buku->setStok(stok);

        cout << "Data buku berhasil diperbarui!\n";
    }

    // DELETE BUKU
    void hapusBuku() {
        cout << "\n=== HAPUS BUKU ===\n";
        string isbn = inputTeksWajib("Masukkan ISBN buku: ");

        auto buku = cariBuku(isbn);
        if (buku == nullptr) {
            cout << "Buku tidak ditemukan!\n";
            return;
        }

        for (const auto& transaksi : daftarTransaksi) {
            if (transaksi->getBuku() == buku &&
                !transaksi->isSudahKembali()) {
                cout << "Buku tidak dapat dihapus karena masih dalam peminjaman!\n";
                return;
            }
        }

        daftarBuku.erase(
            remove(daftarBuku.begin(), daftarBuku.end(), buku),
            daftarBuku.end()
        );

        cout << "Buku berhasil dihapus!\n";
    }

    // PENDAFTARAN ANGGOTA
    void tambahAnggota() {
        cout << "\n=== REGISTRASI ANGGOTA ===\n";

        string id = inputTeksWajib("ID Anggota : ");
        if (cariAnggota(id) != nullptr) {
            cout << "ID anggota sudah terdaftar!\n";
            return;
        }

        string nama = inputTeksWajib("Nama       : ");
        string kategori = inputTeksWajib("Kategori (Siswa/Mahasiswa/Umum): ");

        daftarAnggota.push_back(make_shared<Anggota>(
            id, nama, kategori));

        cout << "Anggota berhasil didaftarkan!\n";
    }

    // MENAMPILKAN ANGGOTA
    void tampilkanAnggota() const {
        cout << "\n========== DAFTAR ANGGOTA ==========\n";

        if (daftarAnggota.empty()) {
            cout << "Belum ada data anggota.\n";
            return;
        }

        for (const auto& anggota : daftarAnggota) {
            anggota->tampilkanInformasi();
        }
    }

    // PENCARIAN BUKU
    void pencarianBuku() const {
        string kata = toLowerStr(inputTeksWajib("\nMasukkan judul/pengarang/kategori: "));
        bool ditemukan = false;

        for (const auto& buku : daftarBuku) {
            string judul = toLowerStr(buku->getJudul());
            string pengarang = toLowerStr(buku->getPengarang());
            string kategori = toLowerStr(buku->getKategori());

            if (judul.find(kata) != string::npos ||
                pengarang.find(kata) != string::npos ||
                kategori.find(kata) != string::npos) {

                buku->tampilkanBuku();
                ditemukan = true;
            }
        }

        if (!ditemukan) {
            cout << "Buku tidak ditemukan!\n";
        }
    }

    // PEMINJAMAN BUKU
    void pinjamBuku() {
        cout << "\n=== PEMINJAMAN BUKU ===\n";

        string isbn = inputTeksWajib("ISBN Buku  : ");
        string idAnggota = inputTeksWajib("ID Anggota : ");

        auto buku = cariBuku(isbn);
        auto anggota = cariAnggota(idAnggota);

        if (buku == nullptr) {
            cout << "Buku dengan ISBN tersebut tidak ditemukan!\n";
            return;
        }

        if (anggota == nullptr) {
            cout << "Anggota dengan ID tersebut tidak ditemukan!\n";
            return;
        }

        // Cek apakah anggota sedang meminjam buku yang sama
        for (const auto& transaksi : daftarTransaksi) {
            if (transaksi->getAnggota() == anggota &&
                transaksi->getBuku() == buku &&
                !transaksi->isSudahKembali()) {
                cout << "Anggota ini masih meminjam buku tersebut dan belum mengembalikannya!\n";
                return;
            }
        }

        if (buku->getStok() <= 0) {
            cout << "Stok buku habis!\n";
            return;
        }

        buku->setStok(buku->getStok() - 1);

        string id = "TR" + to_string(daftarTransaksi.size() + 1);
        auto transaksi = make_shared<Transaksi>(id, buku, anggota);

        daftarTransaksi.push_back(transaksi);

        cout << "\nPeminjaman berhasil!\n";
        transaksi->tampilkanTransaksi();
    }

    // PENGEMBALIAN BUKU
    void kembalikanBuku() {
        string id = toLowerStr(inputTeksWajib("\nMasukkan ID Transaksi: "));

        for (auto& transaksi : daftarTransaksi) {
            if (toLowerStr(transaksi->getIdTransaksi()) == id) {
                transaksi->kembalikanBuku();
                return;
            }
        }

        cout << "Transaksi tidak ditemukan!\n";
    }

    // LAPORAN TRANSAKSI
    void laporanTransaksi() const {
        cout << "\n========== LAPORAN TRANSAKSI ==========\n";

        if (daftarTransaksi.empty()) {
            cout << "Belum ada transaksi.\n";
            return;
        }

        for (const auto& transaksi : daftarTransaksi) {
            transaksi->tampilkanTransaksi();
        }
    }

    // STATUS PEMINJAMAN ANGGOTA
    void statusAnggota(const string& id) const {
        bool ditemukan = false;
        string targetId = toLowerStr(trim(id));

        cout << "\n========== STATUS PEMINJAMAN ==========\n";

        for (const auto& transaksi : daftarTransaksi) {
            if (toLowerStr(transaksi->getAnggota()->getId()) == targetId) {
                transaksi->tampilkanTransaksi();
                ditemukan = true;
            }
        }

        if (!ditemukan) {
            cout << "Belum ada riwayat peminjaman.\n";
        }
    }
};

// ==========================================
// 8. FUNGSI MENU ADMIN
// ==========================================

void menuAdmin(Perpustakaan& perpus) {
    Admin admin("ADM01", "Administrator");
    admin.tampilkanInformasi();

    int pilihan;

    do {
        cout << "\n========== MENU ADMIN ==========\n";
        cout << "1. Tambah Buku\n";
        cout << "2. Lihat Buku\n";
        cout << "3. Ubah Buku\n";
        cout << "4. Hapus Buku\n";
        cout << "5. Tambah Anggota\n";
        cout << "6. Lihat Anggota\n";
        cout << "7. Peminjaman Buku\n";
        cout << "8. Pengembalian Buku\n";
        cout << "9. Laporan Transaksi\n";
        cout << "0. Kembali\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka!\n";
            pilihan = -1;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1: perpus.tambahBuku(); break;
            case 2: perpus.tampilkanBuku(); break;
            case 3: perpus.ubahBuku(); break;
            case 4: perpus.hapusBuku(); break;
            case 5: perpus.tambahAnggota(); break;
            case 6: perpus.tampilkanAnggota(); break;
            case 7: perpus.pinjamBuku(); break;
            case 8: perpus.kembalikanBuku(); break;
            case 9: perpus.laporanTransaksi(); break;
            case 0: cout << "Kembali ke menu utama.\n"; break;
            default: cout << "Pilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);
}

// ==========================================
// 9. FUNGSI MENU ANGGOTA
// ==========================================

void menuAnggota(Perpustakaan& perpus) {
    string id = inputTeksWajib("\nMasukkan ID Anggota: ");

    auto anggota = perpus.cariAnggota(id);
    if (anggota == nullptr) {
        cout << "Anggota tidak ditemukan!\n";
        return;
    }

    anggota->tampilkanInformasi();

    int pilihan;

    do {
        cout << "\n========== MENU ANGGOTA ==========\n";
        cout << "1. Lihat Daftar Buku\n";
        cout << "2. Cari Buku\n";
        cout << "3. Cek Status Peminjaman\n";
        cout << "0. Kembali\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka!\n";
            pilihan = -1;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1: perpus.tampilkanBuku(); break;
            case 2: perpus.pencarianBuku(); break;
            case 3: perpus.statusAnggota(anggota->getId()); break;
            case 0: cout << "Kembali ke menu utama.\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 0);
}

// ==========================================
// 10. PROGRAM UTAMA (MAIN)
// ==========================================

int main() {
    Perpustakaan perpus;
    int pilihan;

    do {
        cout << "\n====================================\n";
        cout << "     SISTEM MANAJEMEN PERPUSTAKAAN\n";
        cout << "====================================\n";
        cout << "1. Login Admin\n";
        cout << "2. Login Anggota\n";
        cout << "3. Keluar\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka!\n";
            pilihan = -1;
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {
            case 1: menuAdmin(perpus); break;
            case 2: menuAnggota(perpus); break;
            case 3:
                cout << "\nTerima kasih telah menggunakan aplikasi!\n";
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }

    } while (pilihan != 3);

    return 0;
}
