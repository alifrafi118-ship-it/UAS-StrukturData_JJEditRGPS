#include "hash_paket.h"
#include <vector>
using namespace std;

static NodePaket *tablePaket[HASH_SIZE] = {nullptr};
static vector<NodePaket *> urutanPaket;

static int hashPaket(int id) {
    return id % HASH_SIZE;
}

void tambahPaket(const Paket &paket) {
    int index = hashPaket(paket.id);

    for (NodePaket *node = tablePaket[index]; node != nullptr; node = node->next) {
        if (node->data.id == paket.id) {
            node->data = paket;
            return;
        }
    }

    NodePaket *nodeBaru = new NodePaket;
    nodeBaru->data = paket;
    nodeBaru->next = tablePaket[index];
    tablePaket[index] = nodeBaru;
    urutanPaket.push_back(nodeBaru);
}

Paket *cariPaketByID(int id) {
    int index = hashPaket(id);

    for (NodePaket *node = tablePaket[index]; node != nullptr; node = node->next) {
        if (node->data.id == id) {
            return &node->data;
        }
    }
    return nullptr;
}

std::vector<Paket> ambilSemuaPaket() {
    std::vector<Paket> hasil;
    hasil.reserve(urutanPaket.size());

    for (NodePaket *node : urutanPaket) {
        hasil.push_back(node->data);
    }
    return hasil;
}