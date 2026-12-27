#include "mahasiswa.h"
#include "lamaran.h"
#include <iostream>
#include <iomanip>
using namespace std;

void createListMahasiswa(ListMahasiswa &L) { L.first = NULL; }

adrMahasiswa alokasiMahasiswa(string nim, string nama, float ipk) {
    adrMahasiswa p = new Mahasiswa;
    p->nim = nim;
    p->nama = nama;
    p->ipk = ipk;
    p->relasiPertama = NULL;
    p->nextMahasiswa = NULL;
    return p;
}

void insertLastMahasiswa(ListMahasiswa &L, adrMahasiswa p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrMahasiswa q = L.first;
        while (q->nextMahasiswa != NULL) q = q->nextMahasiswa;
        q->nextMahasiswa = p;
    }
}

adrMahasiswa findMahasiswa(ListMahasiswa L, string nim) {
    adrMahasiswa p = L.first;
    while (p != NULL && p->nim != nim) p = p->nextMahasiswa;
    return p;
}

void tampilMahasiswa(ListMahasiswa L) {
    if (L.first == NULL) { cout << "Belum ada data mahasiswa.\n"; return; }
    cout << left << setw(14) << "NIM" << setw(24) << "Nama" << setw(6) << "IPK" << "Jml Lamaran\n";
    cout << string(55, '-') << "\n";
    for (adrMahasiswa p = L.first; p != NULL; p = p->nextMahasiswa) {
        int n = 0;
        for (adrRelasi r = p->relasiPertama; r != NULL; r = r->nextRelasi) n++;
        cout << left << setw(14) << p->nim << setw(24) << p->nama
             << setw(6) << fixed << setprecision(2) << p->ipk << n << "\n";
    }
}

void hapusMahasiswa(ListMahasiswa &L, adrMahasiswa p) {
    if (L.first == p) {
        L.first = p->nextMahasiswa;
    } else {
        adrMahasiswa q = L.first;
        while (q->nextMahasiswa != p) q = q->nextMahasiswa;
        q->nextMahasiswa = p->nextMahasiswa;
    }
    delete p;
}
