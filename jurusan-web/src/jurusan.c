/*
 * jurusan.c  -  INTI LOGIKA PROGRAM (bahasa C)
 *
 * Berisi dua algoritma tugas Algoritma & Pemrograman:
 *   1. BUBBLE SORT   -> fungsi bubbleSort()   (mengurutkan jurusan dari skor tertinggi)
 *   2. LINEAR SEARCH -> fungsi linearSearch() (mencari satu jurusan berdasarkan nama)
 *
 * File ini dipakai oleh dua program:
 *   - Web      : di-compile ke WebAssembly (public/jurusan.wasm)
 *   - Terminal : src/jurusan_cli.c (untuk demo / uji dengan gcc)
 *
 * Sengaja TIDAK memakai library standar (stdio.h, string.h) supaya bisa
 * di-compile ke WebAssembly tanpa tambahan apa pun.
 *
 * CATATAN DATA UNIVERSITAS
 * Angka UTBK dan SNBP di bawah adalah PERKIRAAN dari media pendidikan
 * (Mamikos, Tirto, Pojoksatu), bukan data resmi kampus/SNPMB.
 * Disimpan dalam bentuk bilangan bulat x100 (79811 = 798,11). Nilai -1 = belum ada data.
 */

#ifdef __wasm__
  #define EXPORT(n) __attribute__((export_name(n)))
#else
  #define EXPORT(n)
#endif

#define JML_JURUSAN 14
#define JML_TANYA   10
#define MAX_UNIV    3

/* ------------------------------------------------------------------ */
/* DATA                                                                */
/* ------------------------------------------------------------------ */

typedef struct {
    const char *nama;
    int skor;
    int id;          /* nomor asli jurusan, supaya data kampus tetap bisa dicari setelah diurutkan */
} Jurusan;

typedef struct {
    const char *kampus;
    const char *prodi;
    int utbk;        /* perkiraan skor UTBK x100, -1 = belum ada data */
    int snbp;        /* perkiraan rata-rata rapor SNBP x100, -1 = belum ada data */
} Univ;

static const char *NAMA[JML_JURUSAN] = {
    "Teknik Informatika",
    "Teknik Elektro",
    "Teknik Mesin",
    "Teknik Sipil",
    "Arsitektur",
    "Kedokteran",
    "Psikologi",
    "Manajemen",
    "Ekonomi",
    "Hukum",
    "Desain Komunikasi Visual",
    "Ilmu Budaya",
    "Bahasa Asing",
    "Pendidikan Guru"
};

static const char *DESKRIPSI[JML_JURUSAN] = {
    "Membuat program, aplikasi, dan sistem cerdas. Cocok untuk yang suka logika dan memecahkan masalah.",
    "Mempelajari listrik, elektronika, dan sistem kendali. Cocok untuk yang suka alat elektronik dan robot.",
    "Merancang mesin, kendaraan, dan sistem energi. Cocok untuk yang suka mengutak-atik mesin.",
    "Merancang gedung, jalan, jembatan, dan infrastruktur. Cocok untuk yang suka perhitungan struktur.",
    "Merancang bangunan dan ruang yang indah serta fungsional. Cocok untuk yang suka desain dan teknik.",
    "Mempelajari tubuh manusia dan penanganan penyakit. Cocok untuk yang tekun dan peduli kesehatan.",
    "Mempelajari perilaku dan proses mental manusia. Cocok untuk yang peduli perasaan orang lain.",
    "Mengelola organisasi, keuangan, pemasaran, dan usaha. Cocok untuk calon pemimpin dan wirausaha.",
    "Mempelajari uang, pasar, dan kebijakan ekonomi. Cocok untuk yang suka analisis angka dan data.",
    "Mempelajari aturan, keadilan, dan penyelesaian sengketa. Cocok untuk yang suka berargumen dan membaca.",
    "Merancang pesan visual: grafis, ilustrasi, dan media digital. Cocok untuk yang kreatif.",
    "Mempelajari sejarah, budaya, dan masyarakat. Cocok untuk yang suka membaca dan menggali tradisi.",
    "Mempelajari bahasa, sastra, dan budaya negara lain. Cocok untuk yang suka bahasa dan komunikasi.",
    "Menyiapkan calon guru dan pendidik. Cocok untuk yang sabar dan senang mengajar."
};

static const char *PERTANYAAN[JML_TANYA] = {
    "Aku senang menyelesaikan soal hitungan, logika, atau membuat program.",
    "Aku tertarik dengan biologi, tubuh manusia, dan dunia kesehatan.",
    "Aku suka menggambar, mendesain, atau membuat sesuatu yang indah dilihat.",
    "Aku suka membongkar dan merakit mesin, robot, atau alat elektronik.",
    "Aku penasaran bagaimana gedung, jalan, dan jembatan dibangun.",
    "Aku suka memimpin, berjualan, atau mengatur uang dan usaha.",
    "Aku senang berdebat, membaca aturan, dan memperjuangkan keadilan.",
    "Aku peduli perasaan orang lain dan senang membimbing atau mengajari mereka.",
    "Aku tertarik belajar bahasa asing dan mengenal budaya negara lain.",
    "Aku suka membaca sejarah, adat, dan tradisi."
};

/* BOBOT[pertanyaan][jurusan]: seberapa kuat pertanyaan itu mengarah ke jurusan (0-3).
 * Urutan kolom sama dengan NAMA[]:
 * TI, Elektro, Mesin, Sipil, Arsitektur, Kedokteran, Psikologi, Manajemen,
 * Ekonomi, Hukum, DKV, Ilmu Budaya, Bahasa Asing, Pendidikan Guru */
static const int BOBOT[JML_TANYA][JML_JURUSAN] = {
    {3, 2, 2, 2, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 3, 1, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 3, 0, 0, 0},
    {1, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 3, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 3, 3, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 0, 3, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 0, 3},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 3, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 3, 1, 0}
};

/* Kampus unggulan per jurusan (urutan sama dengan NAMA[]) */
static const Univ UNIV[JML_JURUSAN][MAX_UNIV] = {
    /* Teknik Informatika */
    {{"ITB",   "Informatika (STEI-K)", 79811, 9186},
     {"UGM",   "Ilmu Komputer",        76579, 9459},
     {"Undip", "Informatika",          72893, 9411}},
    /* Teknik Elektro */
    {{"ITB",   "Teknik Elektro (STEI-R)", 76279, 9086},
     {"UGM",   "Teknik Elektro",          68700, 9302},
     {"Undip", "Teknik Elektro",          -1,    9049}},
    /* Teknik Mesin */
    {{"ITB",   "Teknik Mesin (FTMD)", 78714, 9139},
     {"UGM",   "Teknik Mesin",        72500, -1},
     {"Undip", "Teknik Mesin",        67977, 9121}},
    /* Teknik Sipil */
    {{"ITB",   "Teknik Sipil (FTSL)", 76730, 9011},
     {"UGM",   "Teknik Sipil",        76900, 9025},
     {"Undip", "Teknik Sipil",        72474, 9269}},
    /* Arsitektur */
    {{"ITB",   "Arsitektur (SAPPK)", 74303, 8906},
     {"UGM",   "Arsitektur",         70000, 9401},
     {"Undip", "Arsitektur",         -1,    9136}},
    /* Kedokteran */
    {{"UGM",   "Pendidikan Dokter", 75000, 9595},
     {"Undip", "Kedokteran",        80987, 9511},
     {"UI",    "Pendidikan Dokter", -1,    9093}},
    /* Psikologi */
    {{"UGM",   "Psikologi", 72300, 9581},
     {"UI",    "Psikologi", -1,    9367},
     {"Undip", "Psikologi", -1,    8691}},
    /* Manajemen */
    {{"ITB",   "Manajemen (SBM)", 79547, 9154},
     {"UGM",   "Manajemen",       73600, 9574},
     {"Undip", "Manajemen",       -1,    9399}},
    /* Ekonomi */
    {{"UGM",   "Ilmu Ekonomi", 70500, 9239},
     {"Undip", "Ekonomi",      -1,    9155},
     {"UI",    "Ilmu Ekonomi", -1,    9070}},
    /* Hukum */
    {{"UGM",   "Ilmu Hukum", 73700, 9579},
     {"Undip", "Ilmu Hukum", -1,    9381},
     {"UI",    "Ilmu Hukum", -1,    9240}},
    /* Desain Komunikasi Visual */
    {{"ITB",            "Desain (FSRD)",            79117, 9149},
     {"ITS",            "Desain Komunikasi Visual", -1,    -1},
     {"ISI Yogyakarta", "Desain Komunikasi Visual", -1,    -1}},
    /* Ilmu Budaya */
    {{"UGM",   "Antropologi Budaya", 67900, 9012},
     {"UI",    "Antropologi Sosial", -1,    9079},
     {"Undip", "Sejarah",            -1,    8766}},
    /* Bahasa Asing */
    {{"UGM",   "Sastra Inggris", 69500, 9261},
     {"UI",    "Sastra Jepang",  -1,    8776},
     {"Undip", "Sastra Jepang",  -1,    8801}},
    /* Pendidikan Guru */
    {{"UNY",   "Pendidikan Guru Sekolah Dasar", 68869, -1},
     {"UPI",   "Pendidikan Guru Sekolah Dasar", -1,    -1},
     {"UNESA", "Pendidikan Guru Sekolah Dasar", -1,    -1}}
};

static Jurusan data[JML_JURUSAN];   /* array yang diurutkan & dicari */
static char buf_cari[64];           /* tempat JavaScript menulis kata kunci pencarian */
static int  jml_banding = 0;        /* statistik bubble sort: jumlah perbandingan */
static int  jml_tukar   = 0;        /* statistik bubble sort: jumlah penukaran    */
static int  jml_langkah = 0;        /* statistik linear search: elemen yg diperiksa */

/* ------------------------------------------------------------------ */
/* ALGORITMA 1: BUBBLE SORT                                            */
/* ------------------------------------------------------------------ */
/*
 * Cara kerja:
 *  - Loop luar (i) mengulang proses sebanyak n-1 putaran.
 *  - Loop dalam (j) membandingkan dua elemen yang bersebelahan: a[j] dan a[j+1].
 *  - Jika urutannya salah (skor kiri < skor kanan), kedua elemen DITUKAR.
 *  - Setiap satu putaran, elemen dengan skor terkecil "menggelembung"
 *    ke posisi paling kanan, sehingga putaran berikutnya
 *    boleh berhenti satu elemen lebih awal (n - i - 1).
 * Hasil: array terurut MENURUN (skor tertinggi di indeks 0 = peringkat 1).
 * Kompleksitas waktu: O(n^2).
 */
static void bubbleSort(Jurusan a[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            jml_banding++;
            if (a[j].skor < a[j + 1].skor) {
                Jurusan temp = a[j];
                a[j]     = a[j + 1];
                a[j + 1] = temp;
                jml_tukar++;
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/* ALGORITMA 2: LINEAR SEARCH                                          */
/* ------------------------------------------------------------------ */

static char hurufKecil(char c)
{
    return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
}

/* Bandingkan dua teks tanpa membedakan huruf besar/kecil. 1 = sama, 0 = beda */
static int samaNama(const char *a, const char *b)
{
    while (*a && *b) {
        if (hurufKecil(*a) != hurufKecil(*b)) return 0;
        a++;
        b++;
    }
    return *a == *b;
}

/*
 * Cara kerja:
 *  - Periksa elemen satu per satu mulai dari indeks 0.
 *  - Jika nama sama dengan yang dicari, langsung kembalikan indeksnya.
 *  - Jika sampai elemen terakhir tidak ketemu, kembalikan -1.
 * Karena array sudah diurutkan bubble sort, indeks + 1 = peringkat jurusan itu.
 * Kompleksitas waktu: O(n).
 */
static int linearSearch(Jurusan a[], int n, const char *cari)
{
    jml_langkah = 0;
    for (int i = 0; i < n; i++) {
        jml_langkah++;
        if (samaNama(a[i].nama, cari)) {
            return i;
        }
    }
    return -1;
}

/* ------------------------------------------------------------------ */
/* FUNGSI YANG DIPANGGIL OLEH WEB (JavaScript) / PROGRAM TERMINAL      */
/* ------------------------------------------------------------------ */

EXPORT("jumlah_pertanyaan")
int jumlah_pertanyaan(void) { return JML_TANYA; }

EXPORT("jumlah_jurusan")
int jumlah_jurusan(void) { return JML_JURUSAN; }

EXPORT("jumlah_univ")
int jumlah_univ(void) { return MAX_UNIV; }

EXPORT("teks_pertanyaan")
const char *teks_pertanyaan(int i) { return PERTANYAAN[i]; }

/* Kosongkan skor & kembalikan urutan awal jurusan */
EXPORT("mulai_ulang")
void mulai_ulang(void)
{
    for (int i = 0; i < JML_JURUSAN; i++) {
        data[i].nama = NAMA[i];
        data[i].skor = 0;
        data[i].id   = i;
    }
    jml_banding = jml_tukar = jml_langkah = 0;
}

/* Simpan jawaban (1-5) untuk pertanyaan ke-q, tambahkan ke skor tiap jurusan */
EXPORT("jawab")
void jawab(int q, int nilai)
{
    for (int j = 0; j < JML_JURUSAN; j++) {
        data[j].skor += nilai * BOBOT[q][j];
    }
}

/* Urutkan hasil dengan BUBBLE SORT */
EXPORT("hitung")
void hitung(void)
{
    jml_banding = 0;
    jml_tukar = 0;
    bubbleSort(data, JML_JURUSAN);
}

/* Data jurusan pada peringkat ke-i (i = 0 adalah peringkat 1) */
EXPORT("nama_peringkat")
const char *nama_peringkat(int i) { return data[i].nama; }

EXPORT("skor_peringkat")
int skor_peringkat(int i) { return data[i].skor; }

EXPORT("id_peringkat")
int id_peringkat(int i) { return data[i].id; }

EXPORT("deskripsi_jurusan")
const char *deskripsi_jurusan(int id) { return DESKRIPSI[id]; }

/* Data kampus untuk jurusan dengan nomor asli id */
EXPORT("univ_kampus")
const char *univ_kampus(int id, int k) { return UNIV[id][k].kampus; }

EXPORT("univ_prodi")
const char *univ_prodi(int id, int k) { return UNIV[id][k].prodi; }

EXPORT("univ_utbk")
int univ_utbk(int id, int k) { return UNIV[id][k].utbk; }

EXPORT("univ_snbp")
int univ_snbp(int id, int k) { return UNIV[id][k].snbp; }

EXPORT("banding_sort")
int banding_sort(void) { return jml_banding; }

EXPORT("tukar_sort")
int tukar_sort(void) { return jml_tukar; }

/* Alamat buffer teks pencarian (JavaScript menulis kata kunci ke sini) */
EXPORT("alamat_buffer")
char *alamat_buffer(void) { return buf_cari; }

/* Cari jurusan dengan LINEAR SEARCH. Mengembalikan peringkat (1..n) atau 0 jika tidak ada */
EXPORT("cari")
int cari(void)
{
    int idx = linearSearch(data, JML_JURUSAN, buf_cari);
    return idx + 1;
}

EXPORT("langkah_cari")
int langkah_cari(void) { return jml_langkah; }
