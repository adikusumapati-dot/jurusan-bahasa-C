# Catatan Presentasi: Bubble Sort dan Linear Search

Dua algoritma ini ada di `src/jurusan.c`. Di tampilan web tidak ada label algoritma, jadi bagian ini yang dipakai untuk menjelaskan ke dosen.

## Alur program

1. Pengguna menjawab 10 pertanyaan (skala 1-5).
2. Fungsi `jawab()` menambah skor ke 14 jurusan memakai tabel `BOBOT`.
3. Fungsi `hitung()` memanggil **`bubbleSort()`** untuk meranking jurusan dari skor tertinggi.
4. Saat pengguna mengetik nama jurusan, fungsi `cari()` memanggil **`linearSearch()`**.
5. JavaScript hanya menampilkan hasil. Semua perhitungan, sort, dan search dijalankan kode C yang di-compile ke WebAssembly.

## 1. Bubble sort (`bubbleSort()` di `src/jurusan.c`)

Fungsinya: mengurutkan 14 jurusan dari skor tertinggi ke terendah, jadi hasil rekomendasi tampil sebagai ranking.

Cara menjelaskan:
- Loop luar `i` mengulang proses sebanyak n-1 putaran.
- Loop dalam `j` membandingkan dua elemen bersebelahan, `a[j]` dan `a[j+1]`.
- Jika skor kiri lebih kecil dari skor kanan, kedua elemen ditukar (urutan salah untuk urutan menurun).
- Setiap putaran, elemen dengan skor terkecil "menggelembung" ke ujung kanan. Itu sebabnya batas loop dalam `n - i - 1` makin kecil.
- Kompleksitas O(n^2). Untuk 14 data ini cukup cepat (91 perbandingan pada kasus terburuk).

Contoh singkat: skor [3, 9, 5]
- Putaran 1: bandingkan 3 dan 9, tukar menjadi [9, 3, 5]. Bandingkan 3 dan 5, tukar menjadi [9, 5, 3].
- Putaran 2: bandingkan 9 dan 5, tidak ditukar. Hasil akhir [9, 5, 3].

Jika ada skor sama, urutan awal dipertahankan karena penukaran hanya terjadi saat skor kiri benar-benar lebih kecil.

## 2. Linear search (`linearSearch()` di `src/jurusan.c`)

Fungsinya: mencari satu jurusan berdasarkan nama yang diketik, lalu menampilkan peringkatnya.

Cara menjelaskan:
- Periksa elemen satu per satu mulai dari indeks 0.
- Jika nama cocok (tanpa membedakan huruf besar/kecil), langsung kembalikan indeksnya.
- Jika sampai elemen terakhir tidak cocok, kembalikan -1, dan web menampilkan "tidak ditemukan".
- Karena array sudah diurutkan bubble sort, indeks + 1 sama dengan peringkat jurusan itu.
- Kompleksitas O(n).

Kalau ditanya "kenapa tidak binary search?": binary search butuh data terurut berdasarkan nama, sedangkan array ini terurut berdasarkan skor. Untuk 14 data, linear search sudah cukup.

## Pertanyaan yang mungkin ditanyakan dosen

- **Kenapa C bisa jalan di web?** Kode C di-compile ke WebAssembly (`jurusan.wasm`), lalu dipanggil dari JavaScript.
- **Apa bedanya versi terminal dan web?** `jurusan_cli.c` memakai `jurusan.c` yang sama. Hanya cara input dan output yang berbeda.
- **Dari mana angka UTBK dan SNBP?** Perkiraan dari media pendidikan (Mamikos, Tirto, Pojoksatu), bukan data resmi. Nilai minimum resmi tidak dipublikasikan, karena SNBT diperingkat sesuai kuota prodi.
- **Bagaimana skor dihitung?** Skor jurusan = jumlah dari (jawaban 1-5 x bobot 0-3) untuk setiap pertanyaan.
