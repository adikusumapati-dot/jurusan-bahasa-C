/*
 * jurusan_cli.c - versi TERMINAL dari program pemilih jurusan.
 * Memakai logika yang sama persis dengan versi web (src/jurusan.c).
 *
 * Compile : gcc src/jurusan_cli.c -o jurusan
 * Jalankan: ./jurusan   (di Windows: jurusan.exe)
 */
#include <stdio.h>
#include <string.h>
#include "jurusan.c"

static void cetakAngka(const char *label, int nilai, int desimal)
{
    if (nilai < 0) { printf("%s: -   ", label); return; }
    if (desimal) { int v = (nilai + 5) / 10; printf("%s: %d,%d   ", label, v / 10, v % 10); }
    else         printf("%s: %d   ", label, (nilai + 50) / 100);
}

int main(void)
{
    mulai_ulang();

    printf("=== PEMILIH JURUSAN ===\n");
    printf("Jawab 1 (tidak sama sekali) sampai 5 (sangat setuju)\n\n");

    for (int q = 0; q < jumlah_pertanyaan(); q++) {
        int nilai = 0;
        while (nilai < 1 || nilai > 5) {
            printf("%d. %s\n   Jawaban (1-5): ", q + 1, teks_pertanyaan(q));
            if (scanf("%d", &nilai) != 1) return 1;
        }
        jawab(q, nilai);
    }

    hitung();   /* BUBBLE SORT */

    printf("\n--- Rekomendasi jurusan ---\n");
    for (int i = 0; i < jumlah_jurusan(); i++) {
        printf("%2d. %-26s skor %d\n", i + 1, nama_peringkat(i), skor_peringkat(i));
    }

    printf("\n--- Kampus untuk 3 jurusan teratas (perkiraan, bukan data resmi) ---\n");
    for (int i = 0; i < 3; i++) {
        int id = id_peringkat(i);
        printf("\n%s\n", nama_peringkat(i));
        for (int k = 0; k < jumlah_univ(); k++) {
            printf("  %-15s %-30s ", univ_kampus(id, k), univ_prodi(id, k));
            cetakAngka("UTBK", univ_utbk(id, k), 0);
            cetakAngka("Rapor", univ_snbp(id, k), 1);
            printf("\n");
        }
    }

    printf("\nCari jurusan (ketik \"selesai\" untuk keluar)\n");
    while (1) {
        printf("Nama jurusan: ");
        if (scanf(" %63[^\n]", buf_cari) != 1) break;
        if (strcmp(buf_cari, "selesai") == 0) break;

        int peringkat = cari();   /* LINEAR SEARCH */
        if (peringkat > 0)
            printf("-> %s ada di peringkat %d\n", buf_cari, peringkat);
        else
            printf("-> %s tidak ditemukan\n", buf_cari);
    }
    return 0;
}
