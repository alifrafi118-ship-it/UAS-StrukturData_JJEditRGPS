ini yang mana 

#include "models.h"
#include "sorting.h"
#include "hash_paket.h"

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// Menampilkan seluruh data paket dalam bentuk tabel.
static void tampilkanTabelPaket(const vector<Paket> &daftarPaket) {
    if (daftarPaket.empty()) {
        cout << "\nBelum ada data paket yang tersedia.\n";
        return;
    }

    cout << "\n";
    cout << string(86, '=') << "\n";
    cout << left
         << setw(8)  << "ID"
         << setw(38) << "Nama Barang"
         << setw(16) << "Kategori"
         << right << setw(18) << "Biaya Dasar (Rp)" << "\n";
    cout << string(86, '-') << "\n";

    for (const Paket &paket : daftarPaket) {
        cout << left
             << setw(8)  << paket.id
             << setw(38) << paket.namaBarang
             << setw(16) << paket.kategori
             << right << setw(18) << paket.biayaDasar << "\n";
    }

    cout << string(86, '=') << "\n";
    cout << "Jumlah paket: " << daftarPaket.size() << "\n";
}

// Selection Sort manual untuk mengurutkan kategori A-Z.
// Jika kategorinya sama, nama barang diurutkan A-Z sebagai urutan tambahan.
static void selectionSortKategori(vector<Paket> &daftarPaket) {
    int n = static_cast<int>(daftarPaket.size());

    for (int i = 0; i < n - 1; i++) {
        int indeksTerkecil = i;

        for (int j = i + 1; j < n; j++) {
            bool kategoriLebihAwal =
                daftarPaket[j].kategori < daftarPaket[indeksTerkecil].kategori;

            bool kategoriSamaNamaLebihAwal =
                daftarPaket[j].kategori == daftarPaket[indeksTerkecil].kategori &&
                daftarPaket[j].namaBarang < daftarPaket[indeksTerkecil].namaBarang;

            if (kategoriLebihAwal || kategoriSamaNamaLebihAwal) {
                indeksTerkecil = j;
            }
        }

        if (indeksTerkecil != i) {
            Paket sementara = daftarPaket[i];
            daftarPaket[i] = daftarPaket[indeksTerkecil];
            daftarPaket[indeksTerkecil] = sementara;
        }
    }
}

// Selection Sort manual untuk biaya dasar.
// ascending = true  : termurah ke termahal
// ascending = false : termahal ke termurah
// Jika biaya sama, ID terkecil ditampilkan lebih dahulu.
static void selectionSortBiaya(vector<Paket> &daftarPaket, bool ascending) {
    int n = static_cast<int>(daftarPaket.size());

    for (int i = 0; i < n - 1; i++) {
        int indeksTerpilih = i;

        for (int j = i + 1; j < n; j++) {
            bool perluDitukar = false;

            if (ascending) {
                perluDitukar =
                    daftarPaket[j].biayaDasar <
                    daftarPaket[indeksTerpilih].biayaDasar;
            } else {
                perluDitukar =
                    daftarPaket[j].biayaDasar >
                    daftarPaket[indeksTerpilih].biayaDasar;
            }

            // Pengurutan tambahan berdasarkan ID jika biaya sama.
            if (daftarPaket[j].biayaDasar ==
                    daftarPaket[indeksTerpilih].biayaDasar &&
                daftarPaket[j].id < daftarPaket[indeksTerpilih].id) {
                perluDitukar = true;
            }

            if (perluDitukar) {
                indeksTerpilih = j;
            }
        }

        if (indeksTerpilih != i) {
            Paket sementara = daftarPaket[i];
            daftarPaket[i] = daftarPaket[indeksTerpilih];
            daftarPaket[indeksTerpilih] = sementara;
        }
    }
}

// Menu utama modul Sorting.
// Data diambil dari Hash Table Daffa melalui ambilSemuaPaket().
void menuSorting() {
    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "           MENU SORTING PAKET\n";
        cout << "========================================\n";
        cout << "1. Urutkan kategori (A-Z)\n";
        cout << "2. Urutkan biaya (Ascending)\n";
        cout << "3. Urutkan biaya (Descending)\n";
        cout << "0. Kembali ke menu utama\n";
        cout << "----------------------------------------\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka. Silakan coba lagi.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 0) {
            cout << "Kembali ke menu utama.\n";
            break;
        }

        if (pilihan < 0 || pilihan > 3) {
            cout << "Pilihan tidak valid. Silakan pilih 0 sampai 3.\n";
            continue;
        }

        // Mengambil salinan data dari Hash Table.
        // Data asli di Hash Table tidak berubah saat proses sorting.
        vector<Paket> daftarPaket = ambilSemuaPaket();

        if (daftarPaket.empty()) {
            cout << "Data paket belum tersedia.\n";
            continue;
        }

        switch (pilihan) {
            case 1:
                selectionSortKategori(daftarPaket);
                cout << "\nHASIL SORTING KATEGORI A-Z\n";
                break;

            case 2:
                selectionSortBiaya(daftarPaket, true);
                cout << "\nHASIL SORTING BIAYA ASCENDING\n";
                break;

            case 3:
                selectionSortBiaya(daftarPaket, false);
                cout << "\nHASIL SORTING BIAYA DESCENDING\n";
                break;
        }

        tampilkanTabelPaket(daftarPaket);

        cout << "\nTekan Enter untuk melanjutkan...";
        cin.get();

    } while (true);
}
