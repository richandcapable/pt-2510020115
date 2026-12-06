# Rancangan Top-Down: Perpustakaan Mini

## 1. Masalah dan Pengguna

Program membantu satu petugas perpustakaan kampus, lewat terminal pada satu komputer, mengelola daftar buku: melihat daftar beserta status tiap buku, mencatat peminjaman atas nama seseorang, mencatat pengembalian, dan mencari buku dari kata di judulnya. Selesai berarti: status buku selalu benar setelah dipinjam atau dikembalikan, buku yang sedang dipinjam tidak bisa dipinjam lagi, masukan salah ditolak tanpa program berhenti atau berputar tanpa akhir, dan pencarian menemukan judul tanpa membedakan huruf besar atau kecil.

## 2. Data yang Disimpan

| Larik, ruang struct, atau variabel | Tipe | Isi | Berubah? |
|---|---|---|---|
| `judul[MAKS_BUKU]` | string | Judul buku (indeks sama di semua larik) | Tidak |
| `pengarang[MAKS_BUKU]` | string | Nama pengarang buku | Tidak |
| `tersedia[MAKS_BUKU]` | bool | true bila buku ada di rak, false bila sedang dipinjam | Ya |
| `peminjam[MAKS_BUKU]` | string | Nama peminjam; "" bila buku tersedia | Ya |
| `jumlah_buku` | int | Banyak buku yang terpakai (awal 6) | Tidak |
| `MAKS_BUKU` | const int | Daya tampung larik (20) | Tidak |

Format satu baris berkas (tugas besar): tidak berlaku untuk Pertemuan 11.

## 3. Bagan Hierarki
```
main
├── bacaBulat
├── tampilkanDaftar
├── pinjamBuku
│   ├── tampilkanDaftar
│   ├── bacaBulat
│   └── bacaTeks
├── kembalikanBuku
│   ├── tampilkanDaftar
│   └── bacaBulat
└── cariJudul
    ├── bacaTeks
    └── memuatKata
```

## 4. Tabel Fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Kembalian | Tahap |
|---|---|---|---|---|
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label (`const string&`), bawah, atas | int | 2 |
| `bacaTeks(label)` | Membaca satu baris teks yang tidak kosong | label (`const string&`) | string | 2 |
| `tampilkanDaftar(judul, pengarang, tersedia, peminjam, jumlah)` | Mencetak daftar buku bernomor beserta status tiap buku | judul, pengarang, tersedia, peminjam: semua const; jumlah | void | 2 |
| `memuatKata(teks, kata)` | Menjawab apakah teks memuat kata, tanpa membedakan huruf besar kecil | teks, kata (`const string&`) | bool | 3 |
| `cariJudul(judul, pengarang, tersedia, peminjam, jumlah)` | Mencetak buku yang judulnya memuat kata kunci dari pengguna | judul, pengarang, tersedia, peminjam: semua const; jumlah | void | 3 |
| `pinjamBuku(judul, pengarang, tersedia, peminjam, jumlah)` | Mencatat satu peminjaman buku yang tersedia | judul, pengarang const; **tersedia, peminjam diubah**; jumlah | void | 4 |
| `kembalikanBuku(judul, pengarang, tersedia, peminjam, jumlah)` | Mencatat satu pengembalian buku yang sedang dipinjam | judul, pengarang const; **tersedia, peminjam diubah**; jumlah | void | 4 |

## 5. Rencana Tahap

| Tahap | Fungsi yang dirinci | Yang sudah bisa dicoba setelah tahap ini |
|---|---|---|
| 1 | `main` dan semua stub | Menu bisa dipilih, tiap pilihan mencetak nama fungsinya |
| 2 | `bacaBulat`, `bacaTeks`, `tampilkanDaftar` | Masukan salah ditolak; menu 1 menampilkan enam buku dan "Tersedia: 5 dari 6 buku" |
| 3 | `memuatKata`, `cariJudul` | Menu 4 mencari judul ("atom" menemukan Atomic Habits) |
| 4 | `pinjamBuku`, `kembalikanBuku` | Semua menu berfungsi; keempat uji bagian 6 bisa dijalankan |

## 6. Uji yang Direncanakan

1. Jalan normal: menu 2, nomor 1, nama "Budi". Hasil: "Laskar Pelangi" dipinjam oleh Budi; menu 1 menampilkan "Dipinjam: Budi".
2. Salah tipe: ketik `abc` pada Pilihan atau pada nomor buku. Hasil: muncul "Harus bilangan bulat ...", diminta ulang, program tidak berputar tanpa akhir.
3. Batas: pinjam buku nomor 3 yang sedang dipinjam Rina (ditolak); kembalikan buku nomor 2 yang tersedia ("tidak sedang dipinjam"); nomor 7 (ditolak); cari "xyz" ("Tidak ada judul yang memuat").
4. Larik berubah: awal "Tersedia: 5 dari 6 buku"; setelah Budi meminjam buku 1 menjadi 4 dari 6; setelah dikembalikan kembali 5 dari 6 dan status buku 1 "Tersedia" lagi.
5. Pencarian: cari "ATOM" menemukan "Atomic Habits" (huruf besar atau kecil tidak dibedakan).
