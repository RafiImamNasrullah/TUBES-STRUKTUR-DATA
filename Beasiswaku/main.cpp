#include <iostream>
#include <cstdlib>
#include <cctype>
#include "mahasiswa.h"
#include "beasiswa.h"
#include "bst.h"
#include "lamaran.h"
using namespace std;

string baca(const string &prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

string buatId(int n) {
    return string("L") + (n < 10 ? "0" : "") + to_string(n);
}

// ulangi sampai input berupa angka dalam rentang [lo, hi]
float bacaAngka(const string &prompt, float lo, float hi) {
    while (true) {
        string s = baca(prompt);
        char *akhir;
        float v = strtof(s.c_str(), &akhir);
        if (!s.empty() && *akhir == '\0' && v >= lo && v <= hi) return v;
        if (!cin) exit(0);
        cout << "Input tidak valid (" << lo << " sampai " << hi << ").\n";
    }
}

string bacaWajib(const string &prompt) {
    while (true) {
        string s = baca(prompt);
        if (!s.empty()) return s;
        if (!cin) exit(0);
        cout << "Tidak boleh kosong.\n";
    }
}

void menu() {
    cout << "\n===== BEASISWAKU =====\n"
         << "1. Tambah Mahasiswa\n"
         << "2. Tambah Beasiswa\n"
         << "3. Ajukan Lamaran\n"          
         << "4. Tampilkan Mahasiswa\n"
         << "5. Tampilkan Beasiswa\n"
         << "6. Tampilkan Lamaran\n"       
         << "7. Cari Beasiswa\n"           
         << "8. Ubah Status Lamaran\n"     
         << "9. Batalkan Lamaran\n"
         << "10. Hapus Beasiswa\n"
         << "11. Hapus Mahasiswa\n"
         << "12. Keluar\n";
}

int main() {
    ListMahasiswa LM;
    ListBeasiswa LB;
    adrNode root;
    createListMahasiswa(LM);
    createListBeasiswa(LB);
    createBST(root);
    int counterLamaran = 0;
    int pilih = -1;

    do {
        menu();
        pilih = atoi(baca("Pilih menu: ").c_str());
        if (!cin) break;

        if (pilih == 1) {
            string nim = bacaWajib("NIM  : ");
            if (findMahasiswa(LM, nim) != NULL) { cout << "NIM sudah terdaftar.\n"; continue; }
            string nama = bacaWajib("Nama : ");
            float ipk = bacaAngka("IPK  : ", 0, 4);
            insertLastMahasiswa(LM, alokasiMahasiswa(nim, nama, ipk));
            cout << "Mahasiswa ditambahkan.\n";

        } else if (pilih == 2) {
            string kode = bacaWajib("Kode beasiswa  : ");
            if (searchBST(root, kode) != NULL) { cout << "Kode sudah dipakai.\n"; continue; }
            string nama = baca("Nama beasiswa  : ");
            string peny = baca("Penyelenggara  : ");
            int kuota = (int) bacaAngka("Kuota          : ", 1, 10000);
            float minIPK = bacaAngka("IPK minimum    : ", 0, 4);
            adrBeasiswa b = alokasiBeasiswa(kode, nama, peny, kuota, minIPK);
            insertLastBeasiswa(LB, b);   // masuk ke MLL
            root = insertBST(root, b);   // masuk ke BST (pointer sama)
            cout << "Beasiswa ditambahkan.\n";

        } else if (pilih == 3) {
            string nim = baca("NIM mahasiswa   : ");
            adrMahasiswa m = findMahasiswa(LM, nim);
            if (m == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; continue; }
            string kode = baca("Kode beasiswa   : ");
            adrNode n = searchBST(root, kode);   // pencarian lewat BST
            if (n == NULL) { cout << "Beasiswa tidak ditemukan.\n"; continue; }
            adrBeasiswa b = n->info;
            if (m->ipk < b->minIPK) { cout << "IPK belum memenuhi syarat minimum.\n"; continue; }
            if (findRelasi(m, kode) != NULL) { cout << "Mahasiswa sudah melamar beasiswa ini.\n"; continue; }
            string tgl = baca("Tanggal (dd-mm-yyyy): ");
            counterLamaran++;
            insertLastRelasi(m, alokasiRelasi(buatId(counterLamaran), tgl, m, b));
            cout << "Lamaran " << buatId(counterLamaran) << " berhasil diajukan (DIPROSES).\n";

        } else if (pilih == 4) {
            tampilMahasiswa(LM);

        } else if (pilih == 5) {
            tampilBeasiswa(LB);
            cout << "\nUrutan kode (in-order BST): ";
            inOrder(root);
            cout << "\n";

        } else if (pilih == 6) {
            tampilLamaran(LM);

        } else if (pilih == 7) {
            string kode = baca("Kode beasiswa yang dicari: ");
            adrNode n = searchBST(root, kode);
            if (n == NULL) { cout << "Beasiswa tidak ditemukan.\n"; continue; }
            adrBeasiswa b = n->info;
            cout << "Ditemukan: " << b->kodeBeasiswa << " - " << b->namaBeasiswa
                 << " (" << b->penyelenggara << "), kuota " << b->kuota
                 << ", min IPK " << b->minIPK << "\n";
            cout << "Pelamar:\n";
            bool ada = false;
            for (adrMahasiswa m = LM.first; m != NULL; m = m->nextMahasiswa) {
                adrRelasi r = findRelasi(m, kode);
                if (r != NULL) {
                    ada = true;
                    cout << "  " << m->nim << " " << m->nama << " [" << r->statusLamaran << "]\n";
                }
            }
            if (!ada) cout << "  (belum ada)\n";

        } else if (pilih == 8) {
            string id = baca("ID lamaran: ");
            adrRelasi r = findRelasiById(LM, id);
            if (r == NULL) { cout << "Lamaran tidak ditemukan.\n"; continue; }
            string st = baca("Status baru (DIPROSES/DITERIMA/DITOLAK): ");
            for (char &c : st) c = toupper(c);
            if (st != "DIPROSES" && st != "DITERIMA" && st != "DITOLAK") {
                cout << "Status tidak valid.\n"; continue;
            }
            if (st == "DITERIMA" && r->statusLamaran != "DITERIMA" &&
                hitungDiterima(LM, r->beasiswa->kodeBeasiswa) >= r->beasiswa->kuota) {
                cout << "Kuota beasiswa sudah penuh.\n"; continue;
            }
            r->statusLamaran = st;
            cout << "Status diperbarui.\n";

        } else if (pilih == 9) {
            string id = baca("ID lamaran: ");
            adrRelasi r = findRelasiById(LM, id);
            if (r == NULL) { cout << "Lamaran tidak ditemukan.\n"; continue; }
            hapusRelasi(r->mahasiswa, id);
            cout << "Lamaran dibatalkan.\n";

        } else if (pilih == 10) {
            string kode = baca("Kode beasiswa: ");
            adrNode n = searchBST(root, kode);
            if (n == NULL) { cout << "Beasiswa tidak ditemukan.\n"; continue; }
            adrBeasiswa b = n->info;
            hapusRelasiBeasiswa(LM, b);       // 1. relasi
            root = deleteBST(root, kode);     // 2. node BST
            hapusBeasiswa(LB, b);             // 3. data di list
            cout << "Beasiswa beserta lamarannya dihapus.\n";

        } else if (pilih == 11) {
            adrMahasiswa m = findMahasiswa(LM, baca("NIM mahasiswa: "));
            if (m == NULL) { cout << "Mahasiswa tidak ditemukan.\n"; continue; }
            hapusSemuaRelasi(m);
            hapusMahasiswa(LM, m);
            cout << "Mahasiswa beserta lamarannya dihapus.\n";

        } else if (pilih == 12) {
            cout << "Program selesai.\n";
        } else {
            cout << "Menu tidak valid.\n";
        }
    } while (pilih != 12);

    return 0;
}
