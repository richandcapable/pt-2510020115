// Perpustakaan Mini - Pertemuan 11 (perancangan top-down)
// Rancangan lengkap ada di rancangan.md. Program ini mengikuti bagan hierarkinya.
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAKS_BUKU = 20; // daya tampung larik

// ---------- Prototipe (persis sesuai tabel fungsi) ----------
int bacaBulat(const string& label, int bawah, int atas);
string bacaTeks(const string& label);
void tampilkanDaftar(const string judul[], const string pengarang[], const bool tersedia[],
                     const string peminjam[], int jumlah);
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[],
                string peminjam[], int jumlah);
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[],
                    string peminjam[], int jumlah);
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[],
               const string peminjam[], int jumlah);
bool memuatKata(const string& teks, const string& kata);

int main() {
    string judul[MAKS_BUKU] = {"Laskar Pelangi", "Bumi Manusia", "Filosofi Teras",
                               "Atomic Habits",  "Negeri 5 Menara", "Dunia Sophie"};
    string pengarang[MAKS_BUKU] = {"Andrea Hirata", "Pramoedya A. Toer", "Henry Manampiring",
                                   "James Clear",   "Ahmad Fuadi",       "Jostein Gaarder"};
    bool tersedia[MAKS_BUKU] = {true, true, false, true, true, true};
    string peminjam[MAKS_BUKU] = {"", "", "Rina", "", "", ""};
    int jumlah_buku = 6;
    int pilihan = 0;
    do {
        cout << "\n=== Perpustakaan Mini ===\n";
        cout << "1. Lihat daftar buku\n";
        cout << "2. Pinjam buku\n";
        cout << "3. Kembalikan buku\n";
        cout << "4. Cari judul\n";
        cout << "0. Selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 4);
        switch (pilihan) {
        case 1:
            tampilkanDaftar(judul, pengarang, tersedia, peminjam, jumlah_buku);
            break;
        case 2:
            pinjamBuku(judul, pengarang, tersedia, peminjam, jumlah_buku);
            break;
        case 3:
            kembalikanBuku(judul, pengarang, tersedia, peminjam, jumlah_buku);
            break;
        case 4:
            cariJudul(judul, pengarang, tersedia, peminjam, jumlah_buku);
            break;
        default:
            cout << "Perpustakaan ditutup. Terima kasih.\n";
        }
    } while (pilihan != 0);
    return 0;
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
int bacaBulat(const string& label, int bawah, int atas) {
    int nilai = 0;
    cout << label << ": ";
    cin >> nilai; // belum divalidasi (dirinci di tahap 2)
    return nilai;
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
string bacaTeks(const string& label) {
    cout << "[belum dirinci] bacaTeks\n";
    return "";
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
void tampilkanDaftar(const string judul[], const string pengarang[], const bool tersedia[],
                     const string peminjam[], int jumlah) {
    cout << "[belum dirinci] tampilkanDaftar\n";
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[],
                string peminjam[], int jumlah) {
    cout << "[belum dirinci] pinjamBuku\n";
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[],
                    string peminjam[], int jumlah) {
    cout << "[belum dirinci] kembalikanBuku\n";
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[],
               const string peminjam[], int jumlah) {
    cout << "[belum dirinci] cariJudul\n";
}

// Pengganti sementara (stub): cukup memberi tahu bahwa ia dipanggil.
bool memuatKata(const string& teks, const string& kata) {
    cout << "[belum dirinci] memuatKata\n";
    return false;
}
