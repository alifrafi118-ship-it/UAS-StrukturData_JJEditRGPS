#ifndef MANIFEST_H
#define MANIFEST_H

#include "model.h"
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Node bucket untuk Separate Chaining pada Hash Table Riwayat Transaksi
struct NodeRiwayat {
    Transaksi data;
    NodeRiwayat* next;
};

// Variabel global yang dikelola modul Manifest & Riwayat Transaksi
extern vector<Paket> manifestKurir;
extern NodeRiwayat* hashTableRiwayat[HASH_SIZE];

// Inisialisasi Hash Table
void initHashTable();
void bersihkanHashTable();

// Pengelolaan Manifest
void tambahPaketKeManifest(int idPaket, vector<Paket>& daftarMasterPaket);
void hapusPaketDariManifest(int idPaket, vector<Paket>& daftarMasterPaket);
void tampilkanManifest();

// Proses Pengiriman & Hash Table Riwayat Transaksi
int hashFunction(const string& idTransaksi);
void prosesPengiriman(int (*funcJarakTerpendek)(int), vector<Paket>& daftarMasterPaket);
void cariRiwayatTransaksi(const string& idTransaksi);

// Data master paket sesuai soal UAS (ID 101 - 120)
vector<Paket> getMasterDataPaket();

#endif
