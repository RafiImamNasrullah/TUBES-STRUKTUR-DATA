#include "beasiswa.h"
#include <iostream>
#include <iomanip>
using namespace std;

void createListBeasiswa(ListBeasiswa &L) { L.first = NULL; }

adrBeasiswa alokasiBeasiswa(string kode, string nama, string penyelenggara, int kuota, float minIPK) {
    adrBeasiswa p = new Beasiswa;
    p->kodeBeasiswa = kode;
    p->namaBeasiswa = nama;
    p->penyelenggara = penyelenggara;
    p->kuota = kuota;
    p->minIPK = minIPK;
    p->nextBeasiswa = NULL;
    return p;
}

void insertLastBeasiswa(ListBeasiswa &L, adrBeasiswa p) {
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrBeasiswa q = L.first;
        while (q->nextBeasiswa != NULL) q = q->nextBeasiswa;
        q->nextBeasiswa = p;
    }
}

void tampilBeasiswa(ListBeasiswa L) {
    if (L.first == NULL) { cout << "Belum ada data beasiswa.\n"; return; }
    cout << left << setw(8) << "Kode" << setw(22) << "Nama" << setw(20) << "Penyelenggara"
         << setw(7) << "Kuota" << "Min IPK\n";
    cout << string(66, '-') << "\n";
    for (adrBeasiswa p = L.first; p != NULL; p = p->nextBeasiswa) {
        cout << left << setw(8) << p->kodeBeasiswa << setw(22) << p->namaBeasiswa
             << setw(20) << p->penyelenggara << setw(7) << p->kuota
             << fixed << setprecision(2) << p->minIPK << "\n";
    }
}

void hapusBeasiswa(ListBeasiswa &L, adrBeasiswa p) {
    if (L.first == p) {
        L.first = p->nextBeasiswa;
    } else {
        adrBeasiswa q = L.first;
        while (q->nextBeasiswa != p) q = q->nextBeasiswa;
        q->nextBeasiswa = p->nextBeasiswa;
    }
    delete p;
}
