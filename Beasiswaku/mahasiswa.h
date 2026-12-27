#ifndef MAHASISWA_H
#define MAHASISWA_H

#include <string>
using namespace std;

struct Relasi;                    
typedef Relasi* adrRelasi;

struct Mahasiswa;
typedef Mahasiswa* adrMahasiswa;

struct Mahasiswa {
    string nim;
    string nama;
    float  ipk;
    adrRelasi relasiPertama;      
    adrMahasiswa nextMahasiswa;
};

struct ListMahasiswa { adrMahasiswa first; };

void createListMahasiswa(ListMahasiswa &L);
adrMahasiswa alokasiMahasiswa(string nim, string nama, float ipk);
void insertLastMahasiswa(ListMahasiswa &L, adrMahasiswa p);
adrMahasiswa findMahasiswa(ListMahasiswa L, string nim);
void tampilMahasiswa(ListMahasiswa L);

void hapusMahasiswa(ListMahasiswa &L, adrMahasiswa p);   // relasi harus dihapus dulu

#endif
