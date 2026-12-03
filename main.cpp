#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "models.h"
#include "graf_distribusi.h"

using namespace std;

void tambahPaket(const Paket &paket);
Paket *cariPaketByID(int id);
vector<Paket> ambilSemuaPaket();
void menuSorting();
void menuSearching();
void menuManifest();

#ifndef MODUL_ANGGOTA_LAIN_LENGKAP

static vector<Paket> penyimpananSementara;

void tambahPaket(const Paket &paket) {
    penyimpananSementara.push_back(paket);
}

Paket *cariPaketByID(int id) {
    for (size_t i = 0; i < penyimpananSementara.size(); i++) {
        if (penyimpananSementara[i].id == id) {
            return &penyimpananSementara[i];
        }
    }
    return nullptr;
}

vector<Paket> ambilSemuaPaket() {
    return penyimpananSementara;
}

void menuSorting() {
    cout << "[Placeholder] Modul Sorting belum tersedia." << endl;
}

void menuSearching() {
    cout << "[Placeholder] Modul Searching belum tersedia." << endl;
}

void menuManifest() {
    cout << "[Placeholder] Modul Manifest belum tersedia." << endl;
}

#endif

static void masukkanPaket(int id, const string &nama, const string &kategori, int biaya) {
    Paket paket;
    paket.id = id;
    paket.namaBarang = nama;
    paket.kategori = kategori;
    paket.biayaDasar = biaya;
    paket.dalamManifest = false;
    paket.sudahTerkirim = false;
    tambahPaket(paket);
}

void initDataPaket() {
    masukkanPaket(101, "Laptop Kerja 14 Inch", "Elektronik", 45000);
    masukkanPaket(102, "Monitor LED 24 Inch", "Elektronik", 65000);
    masukkanPaket(103, "Keyboard Mechanical", "Elektronik", 25000);
    masukkanPaket(104, "Powerbank 20.000 mAh", "Elektronik", 20000);
    masukkanPaket(105, "Printer Inkjet", "Elektronik", 75000);
    masukkanPaket(106, "Berkas Kontrak Kerja", "Dokumen", 15000);
    masukkanPaket(107, "Ijazah & Transkrip", "Dokumen", 18000);
    masukkanPaket(108, "Sertifikat Tanah", "Dokumen", 22000);
    masukkanPaket(109, "Buku Katalog Produk", "Dokumen", 12000);
    masukkanPaket(110, "Dokumen Pajak Tahunan", "Dokumen", 16000);
    masukkanPaket(111, "Jaket Denim Tebal", "Pakaian", 28000);
    masukkanPaket(112, "Sepatu Lari Olahraga", "Pakaian", 32000);
    masukkanPaket(113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000);
    masukkanPaket(114, "Tas Ransel Gunung", "Pakaian", 40000);
    masukkanPaket(115, "Kaos Polos (1 Lusin)", "Pakaian", 35000);
    masukkanPaket(116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000);
    masukkanPaket(117, "Kue Kering Lebaran", "Makanan", 30000);
    masukkanPaket(118, "Madu Hutan Murni", "Makanan", 26000);
    masukkanPaket(119, "Keripik Pisang Cokelat", "Makanan", 14000);
    masukkanPaket(120, "Rendang Kemasan Vakum", "Makanan", 28000);
}

static int bacaAngka(const string &pertanyaan) {
    int nilai;
    cout << pertanyaan;
    while (!(cin >> nilai)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Input harus berupa angka. Coba lagi: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return nilai;
}

static void tampilkanMenu() {
    cout << endl;
    cout << "===== SISTEM MANAJEMEN LOGISTIK & DISTRIBUSI PAKET =====" << endl;
    cout << "1. Urutkan Daftar Paket (Sorting)" << endl;
    cout << "2. Cari Paket Berdasarkan ID / Resi (Hash Table)" << endl;
    cout << "3. Cari Paket Berdasarkan Nama / Rentang Biaya (Searching)" << endl;
    cout << "4. Manajemen Manifest Kurir & Riwayat Transaksi" << endl;
    cout << "5. Simulasi Penelusuran Jaringan Cabang (BFS & DFS)" << endl;
    cout << "6. Hitung Rute Terpendek & Ongkos Kirim (Shortest Path)" << endl;
    cout << "7. Perencanaan Jalur Distribusi Utama (Minimum Spanning Tree)" << endl;
    cout << "0. Keluar" << endl;
}

static void cariPaketBerdasarkanID() {
    int id = bacaAngka("Masukkan ID / Resi paket: ");
    Paket *paket = cariPaketByID(id);

    if (paket == nullptr) {
        cout << "Paket dengan ID " << id << " tidak ditemukan." << endl;
        return;
    }

    cout << "Paket ditemukan:" << endl;
    cout << "ID          : " << paket->id << endl;
    cout << "Nama Barang : " << paket->namaBarang << endl;
    cout << "Kategori    : " << paket->kategori << endl;
    cout << "Biaya Dasar : Rp " << paket->biayaDasar << endl;
    cout << "Manifest    : " << (paket->dalamManifest ? "Ya" : "Tidak") << endl;
    cout << "Terkirim    : " << (paket->sudahTerkirim ? "Ya" : "Belum") << endl;
}

static void simulasiPenelusuran() {
    cout << "Penelusuran jaringan cabang dari Gudang Pusat (Titik 0)" << endl;
    tampilkanBFS(0);
    tampilkanDFS(0);
}

static void hitungRuteTerpendek() {
    int tujuan = bacaAngka("Masukkan kota tujuan (1-9): ");

    if (tujuan < 1 || tujuan >= JUMLAH_KOTA) {
        cout << "Kota tujuan harus antara 1 sampai 9." << endl;
        return;
    }

    hitungShortestPath(tujuan, true);
}

int main() {
    initGraf();
    initDataPaket();

    int pilihan;

    do {
        tampilkanMenu();
        pilihan = bacaAngka("Pilih menu: ");
        cout << endl;

        switch (pilihan) {
            case 1:
                menuSorting();
                break;
            case 2:
                cariPaketBerdasarkanID();
                break;
            case 3:
                menuSearching();
                break;
            case 4:
                menuManifest();
                break;
            case 5:
                simulasiPenelusuran();
                break;
            case 6:
                hitungRuteTerpendek();
                break;
            case 7:
                tampilkanMST();
                break;
            case 0:
                cout << "Terima kasih. Program selesai." << endl;
                break;
            default:
                cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    return 0;
}