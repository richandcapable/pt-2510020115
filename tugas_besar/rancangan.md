# Rancangan Top-Down: Program Kasir Kedai Kopi

Nama / NPM: Muhammad Nabil / 2510020115
Tema: Kasir Kedai Kopi

## 1. Masalah dan pengguna

Program konsol ini dikerjakan untuk membantu kasir atau barista kedai kopi mengelola daftar menu, memproses transaksi pembelian sekaligus mencetak struk, mengurangi stok secara otomatis, serta melihat rekap total pendapatan dan menu terlaris. Program ini dipakai langsung oleh kasir selama operasional kedai. Program dianggap selesai ketika seluruh fitur inti berjalan dengan validasi masukan yang aman, data tersimpan dan termuat ulang dengan benar melalui berkas teks `menu.txt`, serta fitur pencarian menu berfungsi tanpa error maupun warning saat dikompilasi.

## 2. Data yang disimpan

Satu kotak struct `Menu` per catatan, disimpan dalam larik `daftar[MAKS]` (`MAKS = 50`) dengan `jumlah` terpakai.

| Ruang struct | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama` | `string` | Nama menu makanan/minuman | tidak |
| `harga` | `int` | Harga satuan menu dalam Rupiah | tidak |
| `stok` | `int` | Sisa stok menu yang tersedia | ya (berkurang saat transaksi) |
| `terjual` | `int` | Jumlah porsi yang telah terjual | ya (bertambah saat transaksi) |

Format satu baris di berkas teks (`menu.txt`, ruang yang boleh berspasi paling akhir): `harga stok terjual nama`

Contoh: `18000 15 4 Kopi Susu Gula Aren`

## 3. Bagan hierarki

```text
main
 |- bacaBulat            (tingkat 2, dipakai juga oleh tambahMenu dan layaniPembeli)
 |- bacaTeks             (tingkat 2, dipakai oleh tambahMenu)
 |- lihatMenu            (tingkat 1, dipakai juga oleh layaniPembeli)
 |- layaniPembeli        (tingkat 1)
 |    |- lihatMenu       (tingkat 2)
 |    |- bacaBulat       (tingkat 2)
 |- tambahMenu           (tingkat 1)
 |    |- bacaTeks        (tingkat 2)
 |    |- bacaBulat       (tingkat 2)
 |- cetakRekap           (tingkat 1)
 |- cariMenu             (tingkat 1, Pertemuan 16)
 |- muatDaftar           (tingkat 1, Pertemuan 16)
 |- simpanDaftar         (tingkat 1, Pertemuan 16)
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter (const?) | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: memuat berkas, menampilkan pilihan 0–5, memanggil fungsi terkait, dan menyimpan berkas saat keluar. | - | `int` (0) | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang tertentu sampai masukan sah dan membersihkan sisa baris. | `string label`, `int bawah`, `int atas` (salinan) | `int` | 1 |
| `bacaTeks(label)` | Membaca teks yang boleh mengandung spasi dan memastikan isinya tidak kosong. | `string label` (salinan) | `string` | 1 |
| `lihatMenu(daftar, jumlah)` | Menampilkan seluruh daftar menu beserta harga, stok, dan jumlah terjual dalam format tabel rapi. | `const Menu daftar[]`, `int jumlah` | `void` | 2 |
| `tambahMenu(daftar, jumlah)` | Menambahkan catatan menu baru ke dalam larik jika kapasitas belum penuh dan menambah `jumlah`. | `Menu daftar[]`, `int& jumlah` | `void` | 2 |
| `layaniPembeli(daftar, jumlah)` | Memproses transaksi pembelian, memperbarui stok serta jumlah terjual, dan mencetak struk pembayaran. | `Menu daftar[]`, `int jumlah` | `void` | 2 |
| `cetakRekap(daftar, jumlah)` | Menghitung total pendapatan keseluruhan serta menampilkan menu paling laris berdasarkan jumlah terjual. | `const Menu daftar[]`, `int jumlah` | `void` | 2 |
| `cariMenu(daftar, jumlah)` | Mencari menu berdasarkan nama dan menampilkan detail harganya, stoknya, serta jumlah terjualnya. | `const Menu daftar[]`, `int jumlah` | `void` | 3 |
| `muatDaftar(daftar, nama_berkas)` | Membaca seluruh baris data dari berkas teks `menu.txt` ke dalam larik `daftar` saat program dimulai. | `Menu daftar[]`, `string nama_berkas` | `int` | 3 |
| `simpanDaftar(daftar, jumlah, nama_berkas)` | Menyimpan seluruh isi larik `daftar` ke dalam berkas teks `menu.txt` dengan format `harga stok terjual nama`. | `const Menu daftar[]`, `int jumlah`, `string nama_berkas` | `bool` | 3 |

## 5. Rencana tahap

1. Tahap 1 (Pertemuan 15, kerangka): `main` lengkap, semua fungsi stub, validasi masukan `bacaBulat` dan `bacaTeks` siap; menu 0–5 bisa dipilih tanpa error atau warning.
2. Tahap 2 (Pertemuan 15, fitur inti): `lihatMenu` dan `tambahMenu` selesai dan bekerja untuk kasus normal, dilanjutkan penyelesaian `layaniPembeli` dan `cetakRekap`.
3. Tahap 3 (Pertemuan 16): `muatDaftar`, `simpanDaftar`, dan fitur tambahan `cariMenu` diimplementasikan penuh lalu diuji menyeluruh dengan berkas `menu.txt`.

## 6. Uji yang direncanakan

- Jalan normal: Menambah 2–3 menu baru (termasuk nama berspasi seperti `Kopi Susu Gula Aren`), menampilkannya dengan `lihatMenu`, lalu memproses pembelian dan melihat rekap penjualan sesuai hitungan.
- Masukan salah tipe (huruf pada angka): Memasukkan huruf (misal `abc`) atau angka di luar rentang (misal `99` atau `-5`) pada pilihan menu, harga, dan stok; program harus meminta ulang tanpa macet atau masuk *infinite loop*.
- Batas (daftar kosong, daftar penuh, nol): Menjalankan `lihatMenu`, `layaniPembeli`, `cetakRekap`, dan `cariMenu` saat `jumlah == 0`; mengisi stok awal `0`; serta menguji penolakan saat kapasitas `jumlah >= MAKS` (50 menu).
- Berkas: tutup program lalu buka lagi, data masih ada: Menambah menu lalu keluar dengan pilihan `0` (menyimpan ke `menu.txt`), kemudian menjalankan ulang program dan memastikan seluruh menu beserta harga, stok, terjual, dan nama berspasinya termuat ulang dengan utuh.