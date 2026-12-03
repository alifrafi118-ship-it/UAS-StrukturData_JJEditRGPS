#include "manifest.h"

vector<Paket> manifestKurir;
NodeRiwayat* hashTableRiwayat[HASH_SIZE];
static int counterTransaksi = 1;

void initHashTable() {
    for (int i = 0; i < HASH_SIZE; i++) {
        hashTableRiwayat[i] = nullptr;
    }
}

void bersihkanHashTable() {
    for (int i = 0; i < HASH_SIZE; i++) {
        NodeRiwayat* curr = hashTableRiwayat[i];
        while (curr != nullptr) {
            NodeRiwayat* temp = curr;
            curr = curr->next;
            delete temp;
        }
        hashTableRiwayat[i] = nullptr;
    }
}

// =========================================================================
// PENGELOLAAN MANIFEST
// =========================================================================

void tambahPaketKeManifest(int idPaket, vector<Paket>& daftarMasterPaket) {
    for (Paket& p : daftarMasterPaket) {
        if (p.id == idPaket) {
            if (p.sudahTerkirim) {
                cout << "[GAGAL] Paket ID " << idPaket << " (" << p.namaBarang
                     << ") sudah terkirim dan tidak bisa dimuat ulang.\n";
                return;
            }
            if (p.dalamManifest) {
                cout << "[GAGAL] Paket ID " << idPaket << " (" << p.namaBarang
                     << ") sudah ada di dalam manifest.\n";
                return;
            }

            p.dalamManifest = true;
            manifestKurir.push_back(p);
            cout << "[BERHASIL] Paket '" << p.namaBarang << "' (ID: " << p.id
                 << ") ditambahkan ke manifest.\n";
            return;
        }
    }

    cout << "[ERROR] Paket dengan ID " << idPaket << " tidak ditemukan.\n";
}

void hapusPaketDariManifest(int idPaket, vector<Paket>& daftarMasterPaket) {
    for (auto it = manifestKurir.begin(); it != manifestKurir.end(); ++it) {
        if (it->id == idPaket) {
            cout << "[BERHASIL] Paket '" << it->namaBarang << "' (ID: " << idPaket
                 << ") dihapus dari manifest.\n";
            manifestKurir.erase(it);

            // Sinkronkan status flag pada master paket
            for (Paket& p : daftarMasterPaket) {
                if (p.id == idPaket) {
                    p.dalamManifest = false;
                    break;
                }
            }
            return;
        }
    }

    cout << "[GAGAL] Paket dengan ID " << idPaket << " tidak ada di dalam manifest.\n";
}

void tampilkanManifest() {
    cout << "\n===================================================================\n";
    cout << "                 DAFTAR MUATAN KURIR (MANIFEST)                    \n";
    cout << "===================================================================\n";

    if (manifestKurir.empty()) {
        cout << "Manifest saat ini kosong.\n";
        cout << "===================================================================\n";
        return;
    }

    cout << left << setw(6) << "ID"
         << setw(28) << "Nama Barang"
         << setw(14) << "Kategori"
         << right << setw(15) << "Biaya Dasar" << "\n";
    cout << "-------------------------------------------------------------------\n";

    int totalBiayaDasar = 0;
    for (const Paket& p : manifestKurir) {
        cout << left << setw(6) << p.id
             << setw(28) << p.namaBarang
             << setw(14) << p.kategori
             << right << setw(12) << "Rp " << p.biayaDasar << "\n";
        totalBiayaDasar += p.biayaDasar;
    }

    cout << "-------------------------------------------------------------------\n";
    cout << "Jumlah Paket      : " << manifestKurir.size() << "\n";
    cout << "Total Biaya Dasar : Rp " << totalBiayaDasar << "\n";
    cout << "===================================================================\n";
}

// =========================================================================
// PROSES PENGIRIMAN & HASH TABLE RIWAYAT TRANSAKSI
// =========================================================================

int hashFunction(const string& idTransaksi) {
    unsigned long hash = 0;
    for (char c : idTransaksi) {
        hash = (hash * 31 + static_cast<unsigned char>(c)) % HASH_SIZE;
    }
    return static_cast<int>(hash);
}

void prosesPengiriman(int (*funcJarakTerpendek)(int), vector<Paket>& daftarMasterPaket) {
    if (manifestKurir.empty()) {
        cout << "[PERINGATAN] Manifest kosong! Tambahkan paket terlebih dahulu.\n";
        return;
    }

    int kotaTujuan;
    cout << "\nMasukkan Kota Tujuan (Titik 1 - " << JUMLAH_KOTA - 1 << "): ";
    cin >> kotaTujuan;

    if (kotaTujuan < 1 || kotaTujuan >= JUMLAH_KOTA) {
        cout << "[ERROR] Kota tujuan tidak valid!\n";
        return;
    }

    int jarak = funcJarakTerpendek(kotaTujuan);
    if (jarak < 0) {
        cout << "[ERROR] Jarak ke titik " << kotaTujuan << " tidak tersedia / tidak terjangkau.\n";
        return;
    }

    int totalBiayaDasar = 0;
    for (const Paket& p : manifestKurir) {
        totalBiayaDasar += p.biayaDasar;
    }

    int ongkosJarak = jarak * TARIF_PER_KM;
    int totalBiaya = totalBiayaDasar + ongkosJarak;

    string idTrx = "TRX-";
    if (counterTransaksi < 10) idTrx += "0";
    idTrx += to_string(counterTransaksi++);

    Transaksi trx;
    trx.idTransaksi = idTrx;
    trx.kotaTujuan = kotaTujuan;
    trx.daftarPaket = manifestKurir;
    trx.jarakTempuh = jarak;
    trx.totalBiaya = totalBiaya;

    // Perbarui status paket di daftar master menjadi sudah terkirim
    for (const Paket& dikirim : manifestKurir) {
        for (Paket& master : daftarMasterPaket) {
            if (master.id == dikirim.id) {
                master.dalamManifest = false;
                master.sudahTerkirim = true;
                break;
            }
        }
    }

    // Masukkan ke Hash Table (Separate Chaining)
    int index = hashFunction(idTrx);
    NodeRiwayat* nodeBaru = new NodeRiwayat{trx, hashTableRiwayat[index]};
    hashTableRiwayat[index] = nodeBaru;

    // Kosongkan manifest aktif setelah dikirim
    manifestKurir.clear();

    cout << "\n=================== PENGIRIMAN BERHASIL DIPROSES ==================\n";
    cout << "ID Transaksi      : " << trx.idTransaksi << "\n";
    cout << "Kota Tujuan       : Titik " << trx.kotaTujuan << "\n";
    cout << "Jarak Terpendek   : " << trx.jarakTempuh << " km\n";
    cout << "Biaya Dasar Paket : Rp " << totalBiayaDasar << "\n";
    cout << "Ongkos Jarak      : Rp " << ongkosJarak
         << " (" << trx.jarakTempuh << " km x Rp " << TARIF_PER_KM << ")\n";
    cout << "TOTAL BIAYA       : Rp " << trx.totalBiaya << "\n";
    cout << "===================================================================\n";
}

void cariRiwayatTransaksi(const string& idTransaksi) {
    int index = hashFunction(idTransaksi);
    NodeRiwayat* curr = hashTableRiwayat[index];

    while (curr != nullptr) {
        if (curr->data.idTransaksi == idTransaksi) {
            const Transaksi& trx = curr->data;
            int totalBiayaDasar = 0;
            for (const Paket& p : trx.daftarPaket) {
                totalBiayaDasar += p.biayaDasar;
            }
            int ongkosJarak = trx.jarakTempuh * TARIF_PER_KM;

            cout << "\n================ DETAIL RIWAYAT TRANSAKSI =================\n";
            cout << "ID Transaksi      : " << trx.idTransaksi << "\n";
            cout << "Kota Tujuan       : Titik " << trx.kotaTujuan << "\n";
            cout << "Jarak Tempuh      : " << trx.jarakTempuh << " km\n";
            cout << "Total Biaya Dasar : Rp " << totalBiayaDasar << "\n";
            cout << "Ongkos Jarak      : Rp " << ongkosJarak << "\n";
            cout << "Total Biaya       : Rp " << trx.totalBiaya << "\n";
            cout << "-----------------------------------------------------------\n";
            cout << "Daftar Paket:\n";
            for (const Paket& p : trx.daftarPaket) {
                cout << " - [" << p.id << "] " << p.namaBarang
                     << " (" << p.kategori << ") - Rp " << p.biayaDasar << "\n";
            }
            cout << "===========================================================\n";
            return;
        }
        curr = curr->next;
    }

    cout << "[INFO] Transaksi dengan ID '" << idTransaksi << "' tidak ditemukan.\n";
}

vector<Paket> getMasterDataPaket() {
    return {
        {101, "Laptop Kerja 14 Inch", "Elektronik", 45000, false, false},
        {102, "Monitor LED 24 Inch", "Elektronik", 65000, false, false},
        {103, "Keyboard Mechanical", "Elektronik", 25000, false, false},
        {104, "Powerbank 20.000 mAh", "Elektronik", 20000, false, false},
        {105, "Printer Inkjet", "Elektronik", 75000, false, false},
        {106, "Berkas Kontrak Kerja", "Dokumen", 15000, false, false},
        {107, "Ijazah & Transkrip", "Dokumen", 18000, false, false},
        {108, "Sertifikat Tanah", "Dokumen", 22000, false, false},
        {109, "Buku Katalog Produk", "Dokumen", 12000, false, false},
        {110, "Dokumen Pajak Tahunan", "Dokumen", 16000, false, false},
        {111, "Jaket Denim Tebal", "Pakaian", 28000, false, false},
        {112, "Sepatu Lari Olahraga", "Pakaian", 32000, false, false},
        {113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000, false, false},
        {114, "Tas Ransel Gunung", "Pakaian", 40000, false, false},
        {115, "Kaos Polos (1 Lusin)", "Pakaian", 35000, false, false},
        {116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000, false, false},
        {117, "Kue Kering Lebaran", "Makanan", 30000, false, false},
        {118, "Madu Hutan Murni", "Makanan", 26000, false, false},
        {119, "Keripik Pisang Cokelat", "Makanan", 14000, false, false},
        {120, "Rendang Kemasan Vakum", "Makanan", 28000, false, false}
    };
}