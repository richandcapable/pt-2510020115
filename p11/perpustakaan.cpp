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

// Membaca satu bilangan bulat dalam rentang bawah..atas; mengulang sampai masukan sah.
// Jika masukan habis (Ctrl+D / berkas habis) mengembalikan bawah (0 = batal/selesai).
int bacaBulat(const string& label, int bawah, int atas) {
    while (true) {
        cout << label << ": ";
        string baris;
        if (!getline(cin, baris)) {
            return bawah;
        }
        istringstream masukan(baris);
        int nilai = 0;
        char sisa = '\0';
        if (masukan >> nilai && !(masukan >> sisa) && nilai >= bawah && nilai <= atas) {
            return nilai;
        }
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". ";
    }
}

// Membaca satu baris teks yang tidak kosong; mengembalikan "" bila masukan habis.
string bacaTeks(const string& label) {
    while (true) {
        cout << label << ": ";
        string baris;
        if (!getline(cin, baris)) {
            return "";
        }
        if (baris.find_first_not_of(" \t") != string::npos) {
            return baris;
        }
        cout << "Tidak boleh kosong. ";
    }
}

// Mencetak daftar buku bernomor beserta status tiap buku (jumlah tersedia di baris akhir).
void tampilkanDaftar(const string judul[], const string pengarang[], const bool tersedia[],
                     const string peminjam[], int jumlah) {
    cout << "\n" << left << setw(4) << "No" << setw(20) << "Judul" << setw(20) << "Pengarang"
         << "Status\n";
    int ada = 0;
    for (int i = 0; i < jumlah; i++) {
        cout << setw(4) << (i + 1) << setw(20) << judul[i] << setw(20) << pengarang[i];
        if (tersedia[i]) {
            ada++;
            cout << "Tersedia\n";
        } else {
            cout << "Dipinjam: " << peminjam[i] << "\n";
        }
    }
    cout << "Tersedia: " << ada << " dari " << jumlah << " buku\n";
}

// Satu peminjaman: pilih nomor buku yang tersedia, isi nama peminjam, tandai tidak tersedia.
void pinjamBuku(const string judul[], const string pengarang[], bool tersedia[],
                string peminjam[], int jumlah) {
    tampilkanDaftar(judul, pengarang, tersedia, peminjam, jumlah);
    int nomor = bacaBulat("Nomor buku yang dipinjam (0 batal)", 0, jumlah);
    if (nomor == 0) {
        return;
    }
    int i = nomor - 1; // nomor buku 1..jumlah, indeks 0..jumlah-1
    if (!tersedia[i]) {
        cout << "Maaf, \"" << judul[i] << "\" sedang dipinjam " << peminjam[i] << ".\n";
        return;
    }
    string nama = bacaTeks("Nama peminjam");
    if (nama.empty()) {
        return;
    }
    tersedia[i] = false;
    peminjam[i] = nama;
    cout << "\"" << judul[i] << "\" dipinjam oleh " << nama << ".\n";
}

// Satu pengembalian: pilih nomor buku yang sedang dipinjam, lalu tandai tersedia kembali.
void kembalikanBuku(const string judul[], const string pengarang[], bool tersedia[],
                    string peminjam[], int jumlah) {
    tampilkanDaftar(judul, pengarang, tersedia, peminjam, jumlah);
    int nomor = bacaBulat("Nomor buku yang dikembalikan (0 batal)", 0, jumlah);
    if (nomor == 0) {
        return;
    }
    int i = nomor - 1;
    if (tersedia[i]) {
        cout << "\"" << judul[i] << "\" tidak sedang dipinjam.\n";
        return;
    }
    cout << "\"" << judul[i] << "\" dikembalikan oleh " << peminjam[i] << ".\n";
    tersedia[i] = true;
    peminjam[i] = "";
}

// Mencetak buku yang judulnya memuat kata kunci yang diketik pengguna.
void cariJudul(const string judul[], const string pengarang[], const bool tersedia[],
               const string peminjam[], int jumlah) {
    string kata = bacaTeks("Kata kunci judul");
    if (kata.empty()) {
        return;
    }
    int ketemu = 0;
    for (int i = 0; i < jumlah; i++) {
        if (memuatKata(judul[i], kata)) {
            cout << (i + 1) << ". " << judul[i] << " (" << pengarang[i] << ") - ";
            cout << (tersedia[i] ? "Tersedia" : "Dipinjam: " + peminjam[i]) << "\n";
            ketemu++;
        }
    }
    if (ketemu == 0) {
        cout << "Tidak ada judul yang memuat \"" << kata << "\".\n";
    }
}

// Menjawab apakah teks memuat kata, tanpa membedakan huruf besar dan kecil.
bool memuatKata(const string& teks, const string& kata) {
    string t = teks;
    string k = kata;
    for (char& c : t) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    for (char& c : k) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return t.find(k) != string::npos;
}
