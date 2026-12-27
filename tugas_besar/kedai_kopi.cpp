#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;
const string BERKAS = "menu.txt";

// TODO rancangan bagian 2: satu kotak per catatan. Ganti nama dan ruangnya sesuai tema.
struct Menu {
    string nama;
    int harga;
    int stok;
    int terjual;
};

// Pembantu umum (dipakai dari banyak tempat)
int bacaBulat(string label, int bawah, int atas);
string bacaTeks(string label);

// TODO Rancangan bagian 3 dan 4: satu prototipe per kotak pada bagan hierarki
void lihatMenu(const Menu daftar[], int jumlah);
void layaniPembeli(Menu daftar[], int jumlah);
void tambahMenu(Menu daftar[], int& jumlah);
void cetakRekap(const Menu daftar[], int jumlah);
void cariMenu(const Menu daftar[], int jumlah);

// Berkas (Pertemuan 14): wajib ada di Pertemuan 16
int muatDaftar(Menu daftar[], string nama_berkas);
bool simpanDaftar(const Menu daftar[], int jumlah, string nama_berkas);

int main() {
    Menu daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);
    cout << "=== Program Kasir Kedai Kopi ===\n";
    if (jumlah > 0) {
        cout << "Dimuat " << jumlah << " menu dari " << BERKAS << ".\n";
    } else {
        cout << BERKAS << " belum ada; mulai dari daftar kosong.\n";
    }

    int pilihan = 0;
    do {
        cout << "\n1. Lihat Menu\n";
        cout << "2. Layani Pembeli (Struk)\n";
        cout << "3. Tambah Menu Baru\n";
        cout << "4. Rekap Penjualan & Terlaris\n";
        cout << "5. Cari Menu\n";
        cout << "0. Simpan dan selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 5);

        switch (pilihan) {
            case 1:
                lihatMenu(daftar, jumlah);
                break;
            case 2:
                layaniPembeli(daftar, jumlah);
                break;
            case 3:
                tambahMenu(daftar, jumlah);
                break;
            case 4:
                cetakRekap(daftar, jumlah);
                break;
            case 5:
                cariMenu(daftar, jumlah);
                break;
            default:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Tersimpan " << jumlah << " menu ke " << BERKAS
                         << ". Sampai jumpa.\n";
                } else {
                    cout << "Gagal menyimpan ke " << BERKAS << ".\n";
                }
        }
    } while (pilihan != 0);
    return 0;
}

// Pola Pertemuan 7 dan 11: bilangan bulat dalam rentang sampai sah, buang sisa baris.
int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << " sampai " << atas << "): ";
    cin >> nilai;
    while (cin.fail() || nilai < bawah || nilai > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas
             << ". Coba lagi: ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

string bacaTeks(string label) {
    string teks;
    while (true) {
        cout << label;
        getline(cin, teks);
        if (!teks.empty()) {
            return teks;
        }
        cout << "Teks tidak boleh kosong. Coba lagi.\n";
    }
}

void lihatMenu(const Menu daftar[], int jumlah) {
    cout << "\n--- DAFTAR MENU ---\n";
    if (jumlah == 0) {
        cout << "Belum ada menu terdaftar.\n";
        return;
    }

    cout << left << setw(4) << "No"
         << setw(25) << "Nama Menu"
         << right << setw(10) << "Harga"
         << setw(8) << "Stok"
         << setw(10) << "Terjual" << "\n";
    cout << string(57, '-') << "\n";

    for (int i = 0; i < jumlah; i++) {
        cout << left << setw(4) << (i + 1)
             << setw(25) << daftar[i].nama
             << right << setw(10) << daftar[i].harga
             << setw(8) << daftar[i].stok
             << setw(10) << daftar[i].terjual << "\n";
    }
}

void tambahMenu(Menu daftar[], int& jumlah) {
    cout << "\n--- TAMBAH MENU BARU ---\n";
    if (jumlah >= MAKS) {
        cout << "Kapasitas menu sudah penuh (maksimal " << MAKS << ").\n";
        return;
    }

    daftar[jumlah].nama = bacaTeks("Nama menu: ");
    daftar[jumlah].harga = bacaBulat("Harga (Rp)", 1000, 500000);
    daftar[jumlah].stok = bacaBulat("Stok awal", 0, 1000);
    daftar[jumlah].terjual = 0;
    jumlah++;

    cout << "Menu berhasil ditambahkan.\n";
}

// ---------- Stub: ganti satu per satu sesuai rencana tahap ----------

void layaniPembeli(Menu daftar[], int jumlah) {
    cout << "[belum dirinci] layaniPembeli\n";
    (void)daftar;
    (void)jumlah;
}

void cetakRekap(const Menu daftar[], int jumlah) {
    cout << "[belum dirinci] cetakRekap\n";
    (void)daftar;
    (void)jumlah;
}

void cariMenu(const Menu daftar[], int jumlah) {
    cout << "[belum dirinci] cariMenu\n";
    (void)daftar;
    (void)jumlah;
}

int muatDaftar(Menu daftar[], string nama_berkas) {
    (void)daftar;
    (void)nama_berkas;
    return 0;                                   // Pertemuan 16: pola muatDaftar P14
}

bool simpanDaftar(const Menu daftar[], int jumlah, string nama_berkas) {
    (void)daftar;
    (void)jumlah;
    (void)nama_berkas;
    return false;                               // Pertemuan 16: pola simpanDaftar P14
}