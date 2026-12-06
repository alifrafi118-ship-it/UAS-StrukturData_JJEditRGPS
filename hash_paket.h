#ifndef HASH_PAKET_H
#define HASH_PAKET_H

#include "models.h"

struct NodePaket {
    Paket data;
    NodePaket *next;
};

void tambahPaket(const Paket &paket);
Paket *cariPaketByID(int id);
std::vector<Paket> ambilSemuaPaket();

#endif