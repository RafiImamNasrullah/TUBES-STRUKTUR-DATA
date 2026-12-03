#ifndef MAHASISWA_H
#define MAHASISWA_H

#include <string>
using namespace std;

struct Relasi;                    // lamaran, dideklarasikan di lamaran.h
typedef Relasi* adrRelasi;

struct Mahasiswa;
typedef Mahasiswa* adrMahasiswa;

struct Mahasiswa {
    string nim;
    string nama;
    float  ipk;
    adrRelasi relasiPertama;      // list lamaran milik mahasiswa (progres 2)
    adrMahasiswa nextMahasiswa;
};

struct ListMahasiswa { adrMahasiswa first; };

void createListMahasiswa(ListMahasiswa &L);
adrMahasiswa alokasiMahasiswa(string nim, string nama, float ipk);
void insertLastMahasiswa(ListMahasiswa &L, adrMahasiswa p);
adrMahasiswa findMahasiswa(ListMahasiswa L, string nim);
void tampilMahasiswa(ListMahasiswa L);

#endif
