// UTS Praktikum Paket C: Sewa Sepeda Kampus.
// Lengkapi TODO 1 sampai TODO 6 sesuai lembar soal. Bagian yang sudah ada jangan diubah kecuali diminta.
// Bangun dengan baseline kelas; program harus bebas warning. Uji dengan: ./sepeda < contoh_masukan.txt
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main() {
    const int TARIF_AWAL_BIASA = 3000;
    const int TARIF_LANJUT_BIASA = 2000;
    const int MAKS_BIASA = 15000;
    const int TARIF_AWAL_LISTRIK = 8000;
    const int TARIF_LANJUT_LISTRIK = 5000;
    const int MAKS_LISTRIK = 40000;

    int jumlah = 0;
    cout << "=== Sewa Sepeda Kampus ===\n";
    cout << "Jumlah penyewaan: ";
    cin >> jumlah;
    while (cin.fail() || jumlah < 1) {           // contoh pembacaan aman; pakai pola ini untuk durasi
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat paling sedikit 1. Jumlah penyewaan: ";
        cin >> jumlah;
    }
    cin.ignore(1000, '\n');

    cout << fixed << setprecision(2);

    int total = 0;
    int banyak_biasa = 0;
    int banyak_listrik = 0;
    // TODO 5a: deklarasikan penampung biaya tertinggi (mulai -1) dan nama penyewanya.
    int biaya_tertinggi = -1;
    string nama_tertinggi;

    for (int i = 1; i <= jumlah; i++) {
        string nama;
        char jenis = ' ';
        int durasi = 0;

        cout << "\n--- Penyewaan ke-" << i << " dari " << jumlah << " ---\n";

        // TODO 1: baca nama dengan getline sampai sah (tidak kosong dan bukan hanya spasi),
        //         lalu ubah semua hurufnya menjadi huruf besar. Pesan penolakan: "Nama tidak boleh kosong."
        int panjang = 0;
        bool sah = false;
        do {
            cout << "Nama penyewa : ";
            getline(cin, nama);

            panjang = nama.length();
            bool ada_huruf = false;
            for (int k = 0; k < panjang; k++) {
                if (nama[k] != ' ') {
                    ada_huruf = true;
                }
            }

            if (!ada_huruf) {
                cout << "Nama tidak boleh kosong.\n";
            } else {
                sah = true;
            }
        } while (!sah);

        for (int k = 0; k < panjang; k++) {
            nama[k] = static_cast<char>(toupper(nama[k]));
        }

        // TODO 2: baca jenis (char), jadikan huruf besar, ulangi selama bukan 'B' atau 'L'.
        //         Pesan penolakan: "Hanya B (biasa) atau L (listrik). Jenis (B/L): "
        cout << "Jenis (B/L): ";
        cin >> jenis;
        cin.ignore(1000, '\n');
        jenis = static_cast<char>(toupper(jenis));
        while (jenis != 'B' && jenis != 'L') {
            cout << "Hanya B (biasa) atau L (listrik). Jenis (B/L): ";
            cin >> jenis;
            cin.ignore(1000, '\n');
            jenis = static_cast<char>(toupper(jenis));
        }

        // TODO 3: baca durasi dengan aman (bilangan bulat 1 sampai 12), pola seperti jumlah di atas.
        //         Pesan penolakan: "Harus bilangan bulat 1 sampai 12. Durasi (jam): "
        cout << "Durasi (jam, 1-12): ";
        cin >> durasi;
        while (cin.fail() || durasi < 1 || durasi > 12) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Harus bilangan bulat 1 sampai 12. Durasi (jam): ";
            cin >> durasi;
        }
        cin.ignore(1000, '\n');

        // TODO 4: hitung biaya dan tentukan nama_jenis ("Biasa" atau "Listrik"):
        //         biaya = tarif awal + (durasi - 1) * tarif lanjut, lalu dibatasi tarif maksimum jenisnya.
        //         Tambah banyak_biasa atau banyak_listrik.
        int biaya = 0;
        string nama_jenis;
        if (jenis == 'B') {
            nama_jenis = "Biasa";
            biaya = TARIF_AWAL_BIASA + (durasi - 1) * TARIF_LANJUT_BIASA;
            if (biaya > MAKS_BIASA) {
                biaya = MAKS_BIASA;
            }
            banyak_biasa++;
        } else {
            nama_jenis = "Listrik";
            biaya = TARIF_AWAL_LISTRIK + (durasi - 1) * TARIF_LANJUT_LISTRIK;
            if (biaya > MAKS_LISTRIK) {
                biaya = MAKS_LISTRIK;
            }
            banyak_listrik++;
        }

        cout << "  " << left << setw(16) << nama << setw(8) << nama_jenis
             << right << setw(4) << durasi << " jam" << setw(9) << biaya << "\n";

        total += biaya;
        // TODO 5b: perbarui biaya tertinggi dan nama penyewanya bila biaya ini lebih tinggi.
        if (biaya > biaya_tertinggi) {
            biaya_tertinggi = biaya;
            nama_tertinggi = nama;
        }
    }

    cout << "\n=== Rekap Hari Ini ===\n";
    cout << "Jumlah penyewaan : " << jumlah << "\n";
    cout << "Sepeda biasa     : " << banyak_biasa << "\n";
    cout << "Sepeda listrik   : " << banyak_listrik << "\n";
    cout << "Total pendapatan : " << total << "\n";
    cout << "Rata-rata biaya  : " << static_cast<double>(total) / jumlah << "\n";
    // TODO 5c: cetak "Tertinggi        : " diikuti nama dan biaya tertinggi dalam kurung.
    cout << "Tertinggi        : " << nama_tertinggi << " (" << biaya_tertinggi << ")\n";

    cout << "\nSebaran jenis:\n";
    // TODO 6: dua baris batang, satu untuk Biasa dan satu untuk Listrik, memakai perulangan bersarang:
    //         perulangan luar memilih label dan jumlahnya, perulangan dalam mencetak tanda # sebanyak itu.
    //         Format tiap baris: label rata kiri selebar 8, lalu "| ", batang, spasi, jumlah. Contoh: "Biasa   | ## 2"
    for (int b = 0; b < 2; b++) {
        string label;
        int banyak = 0;
        if (b == 0) {
            label = "Biasa";
            banyak = banyak_biasa;
        } else {
            label = "Listrik";
            banyak = banyak_listrik;
        }
        cout << left << setw(8) << label << "| ";
        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }
        cout << " " << banyak << "\n";
    }

    return 0;
}