#include "models.h"
#include "searching.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

static string keHurufKecil(string s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = tolower(s[i]);
    return s;
}

static bool lebihMurah(const Paket& a, const Paket& b) {
    return a.biayaDasar < b.biayaDasar;
}

static int batasBawah(const vector<Paket>& v, int target) {
    int kiri = 0, kanan = v.size();
    while (kiri < kanan) {
        int tengah = (kiri + kanan) / 2;
        if (v[tengah].biayaDasar < target) kiri = tengah + 1;
        else kanan = tengah;
    }
    return kiri;
}

static int batasAtas(const vector<Paket>& v, int target) {
    int kiri = 0, kanan = v.size();
    while (kiri < kanan) {
        int tengah = (kiri + kanan) / 2;
        if (v[tengah].biayaDasar <= target) kiri = tengah + 1;
        else kanan = tengah;
    }
    return kiri;
}

vector<Paket> cariBerdasarkanNama(const vector<Paket>& data, const string& keyword) {
    vector<Paket> hasil;
    string kunci = keHurufKecil(keyword);

    for (size_t i = 0; i < data.size(); i++) {
        string nama = keHurufKecil(data[i].namaBarang);
        if (nama.find(kunci) != string::npos)
            hasil.push_back(data[i]);
    }
    return hasil;
}

vector<Paket> cariBerdasarkanRentangBiaya(const vector<Paket>& data,
                                          int biayaMin, int biayaMax) {
    vector<Paket> hasil;
    if (biayaMin > biayaMax) swap(biayaMin, biayaMax);

    vector<Paket> terurut = data;
    sort(terurut.begin(), terurut.end(), lebihMurah);

    int awal = batasBawah(terurut, biayaMin);
    int akhir = batasAtas(terurut, biayaMax);

    for (int i = awal; i < akhir; i++)
        hasil.push_back(terurut[i]);
    return hasil;
}

void tampilkanHasilPencarian(const vector<Paket>& hasil) {
    if (hasil.empty()) {
        cout << "\n  Paket tidak ditemukan.\n";
        return;
    }
    cout << "\n  Ditemukan " << hasil.size() << " paket:\n";
    cout << "  " << string(68, '-') << "\n";
    cout << "  " << left << setw(6) << "ID" << setw(32) << "Nama Barang"
         << setw(14) << "Kategori" << "Biaya Dasar\n";
    cout << "  " << string(68, '-') << "\n";
    for (size_t i = 0; i < hasil.size(); i++) {
        cout << "  " << left << setw(6) << hasil[i].id
             << setw(32) << hasil[i].namaBarang
             << setw(14) << hasil[i].kategori
             << "Rp " << hasil[i].biayaDasar << "\n";
    }
    cout << "  " << string(68, '-') << "\n";
}

void menuPencarian(const vector<Paket>& data) {
    int pilihan;
    do {
        cout << "\nPENCARIAN PAKET\n";
        cout << "  1. Cari berdasarkan Nama Barang\n";
        cout << "  2. Cari berdasarkan Rentang Biaya\n";
        cout << "  0. Kembali\n";
        cout << "  Pilih: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n  Input harus berupa angka.\n";
            pilihan = -1;
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 1) {
            string keyword;
            cout << "  Masukkan nama barang / kata kunci: ";
            getline(cin, keyword);
            tampilkanHasilPencarian(cariBerdasarkanNama(data, keyword));
        } else if (pilihan == 2) {
            int minimum, maksimum;
            cout << "  Biaya minimum (Rp): ";
            cin >> minimum;
            cout << "  Biaya maksimum (Rp): ";
            cin >> maksimum;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\n  Input harus berupa angka.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            tampilkanHasilPencarian(cariBerdasarkanRentangBiaya(data, minimum, maksimum));
        } else if (pilihan != 0) {
            cout << "\n  Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}