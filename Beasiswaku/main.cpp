#include <iostream>
#include <cstdlib>
#include "mahasiswa.h"
#include "beasiswa.h"
#include "bst.h"
using namespace std;

string baca(const string &prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

void menu() {
    cout << "\n===== BEASISWAKU =====\n"
         << "1. Tambah Mahasiswa\n"
         << "2. Tambah Beasiswa\n"
         << "3. Tampilkan Mahasiswa\n"
         << "4. Tampilkan Beasiswa\n"
         << "5. Keluar\n";
}

int main() {
    ListMahasiswa LM;
    ListBeasiswa LB;
    adrNode root;
    createListMahasiswa(LM);
    createListBeasiswa(LB);
    createBST(root);
    int pilih = 0;

    do {
        menu();
        pilih = atoi(baca("Pilih menu: ").c_str());

        if (pilih == 1) {
            string nim = baca("NIM  : ");
            if (findMahasiswa(LM, nim) != NULL) { cout << "NIM sudah terdaftar.\n"; continue; }
            string nama = baca("Nama : ");
            float ipk = atof(baca("IPK  : ").c_str());
            insertLastMahasiswa(LM, alokasiMahasiswa(nim, nama, ipk));
            cout << "Mahasiswa ditambahkan.\n";

        } else if (pilih == 2) {
            string kode = baca("Kode beasiswa  : ");
            if (searchBST(root, kode) != NULL) { cout << "Kode sudah dipakai.\n"; continue; }
            string nama = baca("Nama beasiswa  : ");
            string peny = baca("Penyelenggara  : ");
            int kuota = atoi(baca("Kuota          : ").c_str());
            float minIPK = atof(baca("IPK minimum    : ").c_str());
            adrBeasiswa b = alokasiBeasiswa(kode, nama, peny, kuota, minIPK);
            insertLastBeasiswa(LB, b);   
            root = insertBST(root, b);   
            cout << "Beasiswa ditambahkan.\n";

        } else if (pilih == 3) {
            tampilMahasiswa(LM);

        } else if (pilih == 4) {
            tampilBeasiswa(LB);
            cout << "\nUrutan kode (in-order BST): ";
            inOrder(root);
            cout << "\n";

        } else if (pilih == 5) {
            cout << "Program selesai.\n";
        } else {
            cout << "Menu tidak valid.\n";
        }
    } while (pilih != 5);

    return 0;
}
