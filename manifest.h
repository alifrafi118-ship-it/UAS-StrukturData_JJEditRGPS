#ifndef MANIFEST_H
#define MANIFEST_H

#include "models.h"
#include <string>
#include <vector>

using namespace std;

struct NodeRiwayat {
    Transaksi data;
    NodeRiwayat* next;
};

void initHashTableRiwayat();
void bersihkanHashTableRiwayat();
void tambahPaketKeManifest(int idPaket);
void hapusPaketDariManifest(int idPaket);
void tampilkanManifest();
void prosesPengiriman();
void cariRiwayatTransaksi(const string& idTransaksi);
void menuManifest();

#endif
