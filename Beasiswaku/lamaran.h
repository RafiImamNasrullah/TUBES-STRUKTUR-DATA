#ifndef LAMARAN_H
#define LAMARAN_H

// Dikerjakan di progres 2: struct sudah disiapkan, fungsinya menyusul (lamaran.cpp).
// Lamaran = node relasi yang menghubungkan Mahasiswa (parent) ke Beasiswa (child).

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

#endif
