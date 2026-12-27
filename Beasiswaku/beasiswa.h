#ifndef BEASISWA_H
#define BEASISWA_H

#include <string>
using namespace std;

struct Beasiswa;
typedef Beasiswa* adrBeasiswa;

struct Beasiswa {
    string kodeBeasiswa;
    string namaBeasiswa;
    string penyelenggara;
    int    kuota;
    float  minIPK;
    adrBeasiswa nextBeasiswa;
};

struct ListBeasiswa { adrBeasiswa first; };

void createListBeasiswa(ListBeasiswa &L);
adrBeasiswa alokasiBeasiswa(string kode, string nama, string penyelenggara, int kuota, float minIPK);
void insertLastBeasiswa(ListBeasiswa &L, adrBeasiswa p);
void tampilBeasiswa(ListBeasiswa L);

void hapusBeasiswa(ListBeasiswa &L, adrBeasiswa p);   // relasi dan node BST dihapus dulu

#endif
