#include "lamaran.h"
#include <iostream>
using namespace std;

adrRelasi alokasiRelasi(string id, string tanggal, adrMahasiswa m, adrBeasiswa b) {
    adrRelasi r = new Relasi;
    r->idLamaran = id;
    r->statusLamaran = "DIPROSES";
    r->tanggal = tanggal;
    r->mahasiswa = m;
    r->beasiswa = b;
    r->nextRelasi = NULL;
    return r;
}

void insertLastRelasi(adrMahasiswa m, adrRelasi r) {
    if (m->relasiPertama == NULL) {
        m->relasiPertama = r;
    } else {
        adrRelasi q = m->relasiPertama;
        while (q->nextRelasi != NULL) q = q->nextRelasi;
        q->nextRelasi = r;
    }
}

adrRelasi findRelasi(adrMahasiswa m, string kodeBeasiswa) {
    adrRelasi r = m->relasiPertama;
    while (r != NULL && r->beasiswa->kodeBeasiswa != kodeBeasiswa) r = r->nextRelasi;
    return r;
}

adrRelasi findRelasiById(ListMahasiswa L, string idLamaran) {
    for (adrMahasiswa m = L.first; m != NULL; m = m->nextMahasiswa) {
        for (adrRelasi r = m->relasiPertama; r != NULL; r = r->nextRelasi) {
            if (r->idLamaran == idLamaran) return r;
        }
    }
    return NULL;
}

int hitungDiterima(ListMahasiswa L, string kodeBeasiswa) {
    int n = 0;
    for (adrMahasiswa m = L.first; m != NULL; m = m->nextMahasiswa) {
        for (adrRelasi r = m->relasiPertama; r != NULL; r = r->nextRelasi) {
            if (r->beasiswa->kodeBeasiswa == kodeBeasiswa && r->statusLamaran == "DITERIMA") n++;
        }
    }
    return n;
}

void tampilLamaran(ListMahasiswa L) {
    bool ada = false;
    for (adrMahasiswa m = L.first; m != NULL; m = m->nextMahasiswa) {
        if (m->relasiPertama == NULL) continue;
        ada = true;
        cout << m->nim << " - " << m->nama << "\n";
        for (adrRelasi r = m->relasiPertama; r != NULL; r = r->nextRelasi) {
            cout << "   " << r->idLamaran << " [" << r->statusLamaran << "] -> "
                 << r->beasiswa->kodeBeasiswa << " (" << r->beasiswa->namaBeasiswa
                 << "), tgl " << r->tanggal << "\n";
        }
    }
    if (!ada) cout << "Belum ada lamaran.\n";
}

bool hapusRelasi(adrMahasiswa m, string idLamaran) {
    adrRelasi prev = NULL, r = m->relasiPertama;
    while (r != NULL && r->idLamaran != idLamaran) { prev = r; r = r->nextRelasi; }
    if (r == NULL) return false;
    if (prev == NULL) m->relasiPertama = r->nextRelasi;
    else prev->nextRelasi = r->nextRelasi;
    delete r;
    return true;
}

void hapusSemuaRelasi(adrMahasiswa m) {
    while (m->relasiPertama != NULL) {
        adrRelasi r = m->relasiPertama;
        m->relasiPertama = r->nextRelasi;
        delete r;
    }
}

// hapus semua lamaran yang menunjuk ke beasiswa b, dari semua mahasiswa
void hapusRelasiBeasiswa(ListMahasiswa L, adrBeasiswa b) {
    for (adrMahasiswa m = L.first; m != NULL; m = m->nextMahasiswa) {
        adrRelasi r = findRelasi(m, b->kodeBeasiswa);
        if (r != NULL) hapusRelasi(m, r->idLamaran);
    }
}
