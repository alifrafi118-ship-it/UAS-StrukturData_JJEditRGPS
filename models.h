#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>
using namespace std;

const int JUMLAH_KOTA = 10;
const int TARIF_PER_KM = 4000;
const int HASH_SIZE = 23;

struct Paket {
    int id;
    string namaBarang;
    string kategori;
    int biayaDasar;
    bool dalamManifest;
    bool sudahTerkirim;
};

struct Transaksi {
    string idTransaksi;
    int kotaTujuan;
    vector<Paket> daftarPaket;
    int jarakTempuh;
    int totalBiaya;
};

struct Edge {
    int asal;
    int tujuan;
    int berat;
};

#endif