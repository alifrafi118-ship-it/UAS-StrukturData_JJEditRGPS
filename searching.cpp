#include "models.h"
#include "searching.h"

#include <cctype>
#include <iomanip>
#include <iostream>

using namespace std;

vector<Paket> ambilSemuaPaket();

static string keHurufKecil(string s) {
    for (char& c : s)
        c = tolower(c);
    return s;
}

vector<Paket> cariBerdasarkanNama(const vector<Paket>& data, const string& keyword) {
    vector<Paket> hasil;
    string kunci = keHurufKecil(keyword);

    for (const Paket& p : data) {
        if (keHurufKecil(p.namaBarang).find(kunci) != string::npos)
            hasil.push_back(p);
    }
    return hasil;
}

vector<Paket> cariBerdasarkanRentangBiaya(const vector<Paket>& data,
                                          int biayaMin, int biayaMax) {
    vector<Paket> hasil;

    for (const Paket& p : data) {
        if (p.biayaDasar >= biayaMin && p.biayaDasar <= biayaMax)
            hasil.push_back(p);
    }
    return hasil;
}

static void tampilkan(const vector<Paket>& hasil) {
    if (hasil.empty()) {
        cout << "\n  Paket tidak ditemukan.\n";
        return;
    }
    cout << "\n  Ditemukan " << hasil.size() << " paket:\n";
    for (const Paket& p : hasil) {
        cout << "  " << left << setw(6) << p.id
             << setw(32) << p.namaBarang
             << setw(14) << p.kategori
             << "Rp " << p.biayaDasar << "\n";
    }
}

void menuSearching() {
    vector<Paket> data = ambilSemuaPaket();
    int pilihan;

    do {
        cout << "\n===== PENCARIAN PAKET =====\n";
        cout << "  1. Cari berdasarkan Nama Barang\n";
        cout << "  2. Cari berdasarkan Rentang Biaya\n";
        cout << "  0. Kembali\n";
        cout << "  Pilih: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            string keyword;
            cout << "  Masukkan nama barang: ";
            getline(cin, keyword);
            tampilkan(cariBerdasarkanNama(data, keyword));
        } else if (pilihan == 2) {
            int minimum, maksimum;
            cout << "  Biaya minimum (Rp): ";
            cin >> minimum;
            cout << "  Biaya maksimum (Rp): ";
            cin >> maksimum;
            tampilkan(cariBerdasarkanRentangBiaya(data, minimum, maksimum));
        } else if (pilihan != 0) {
            cout << "  Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}