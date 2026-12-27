#ifndef LAMARAN_H
#define LAMARAN_H

// Progres 2: Lamaran = node relasi yang menghubungkan Mahasiswa (parent) ke Beasiswa (child).
// Setiap mahasiswa menyimpan list lamarannya sendiri lewat relasiPertama (MLL N-to-M).

#include <string>
#include "mahasiswa.h"
#include "beasiswa.h"
using namespace std;

struct Relasi {
    string idLamaran;
    string statusLamaran;   // DIPROSES / DITERIMA / DITOLAK
    string tanggal;
    adrMahasiswa mahasiswa; // pemilik lamaran
    adrBeasiswa  beasiswa;  // beasiswa yang dilamar
    adrRelasi nextRelasi;
};

adrRelasi alokasiRelasi(string id, string tanggal, adrMahasiswa m, adrBeasiswa b);
void      insertLastRelasi(adrMahasiswa m, adrRelasi r);
adrRelasi findRelasi(adrMahasiswa m, string kodeBeasiswa);   // cegah lamaran ganda
adrRelasi findRelasiById(ListMahasiswa L, string idLamaran);
int       hitungDiterima(ListMahasiswa L, string kodeBeasiswa); // cek kuota
void      tampilLamaran(ListMahasiswa L);

// Final: hapus lamaran
bool hapusRelasi(adrMahasiswa m, string idLamaran);
void hapusSemuaRelasi(adrMahasiswa m);
void hapusRelasiBeasiswa(ListMahasiswa L, adrBeasiswa b);

#endif
