#include "manifest.h"
#include "graf_distribusi.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

Paket* cariPaketByID(int id);

static vector<Paket> manifestKurir;
static NodeRiwayat* hashTableRiwayat[HASH_SIZE] = {nullptr};
static int counterTransaksi = 1;

void initHashTableRiwayat() {
    for (int i = 0; i < HASH_SIZE; i++) {
        hashTableRiwayat[i] = nullptr;
    }
}

void bersihkanHashTableRiwayat() {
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

void tambahPaketKeManifest(int idPaket) {
    Paket* p = cariPaketByID(idPaket);
    if (p == nullptr) {
        cout << "[ERROR] Paket dengan ID " << idPaket << " tidak ditemukan.\n";
        return;
    }
    if (p->sudahTerkirim) {
        cout << "[GAGAL] Paket ID " << idPaket << " (" << p->namaBarang
             << ") sudah terkirim dan tidak bisa dimuat ulang.\n";
        return;
    }
    if (p->dalamManifest) {
        cout << "[GAGAL] Paket ID " << idPaket << " (" << p->namaBarang
             << ") sudah ada di dalam manifest.\n";
        return;
    }

    p->dalamManifest = true;
    manifestKurir.push_back(*p);
    cout << "[BERHASIL] Paket '" << p->namaBarang << "' (ID: " << p->id
         << ") ditambahkan ke manifest.\n";
}

void hapusPaketDariManifest(int idPaket) {
    for (auto it = manifestKurir.begin(); it != manifestKurir.end(); ++it) {
        if (it->id == idPaket) {
            cout << "[BERHASIL] Paket '" << it->namaBarang << "' (ID: " << idPaket
                 << ") dihapus dari manifest.\n";
            manifestKurir.erase(it);

            Paket* p = cariPaketByID(idPaket);
            if (p != nullptr) {
                p->dalamManifest = false;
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

static int hashFunctionRiwayat(const string& idTransaksi) {
    unsigned long hash = 0;
    for (char c : idTransaksi) {
        hash = (hash * 31 + static_cast<unsigned char>(c)) % HASH_SIZE;
    }
    return static_cast<int>(hash);
}

void prosesPengiriman() {
    if (manifestKurir.empty()) {
        cout << "[PERINGATAN] Manifest kosong! Tambahkan paket terlebih dahulu.\n";
        return;
    }

    int kotaTujuan;
    cout << "\nMasukkan Kota Tujuan (Titik 1 - " << JUMLAH_KOTA - 1 << "): ";
    if (!(cin >> kotaTujuan)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] Input harus berupa angka!\n";
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (kotaTujuan < 1 || kotaTujuan >= JUMLAH_KOTA) {
        cout << "[ERROR] Kota tujuan tidak valid!\n";
        return;
    }

    int jarak = hitungShortestPath(kotaTujuan, false);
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

    for (const Paket& dikirim : manifestKurir) {
        Paket* master = cariPaketByID(dikirim.id);
        if (master != nullptr) {
            master->dalamManifest = false;
            master->sudahTerkirim = true;
        }
    }

    int index = hashFunctionRiwayat(idTrx);
    NodeRiwayat* nodeBaru = new NodeRiwayat{trx, hashTableRiwayat[index]};
    hashTableRiwayat[index] = nodeBaru;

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
    int index = hashFunctionRiwayat(idTransaksi);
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

void menuManifest() {
    int pilihan;
    do {
        cout << "\n--- MENU MANIFEST KURIR & RIWAYAT TRANSAKSI ---\n";
        cout << "1. Tambah Paket ke Manifest\n";
        cout << "2. Hapus Paket dari Manifest\n";
        cout << "3. Tampilkan Daftar Muatan (Manifest)\n";
        cout << "4. Proses Pengiriman Kloter Ini\n";
        cout << "5. Cari Riwayat Transaksi (ID Transaksi)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih sub-menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[ERROR] Input harus berupa angka.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 1) {
            int id;
            cout << "Masukkan ID Paket yang akan dimuat: ";
            if (cin >> id) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                tambahPaketKeManifest(id);
            } else {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "[ERROR] ID harus angka.\n";
            }
        } else if (pilihan == 2) {
            int id;
            cout << "Masukkan ID Paket yang akan dihapus dari manifest: ";
            if (cin >> id) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                hapusPaketDariManifest(id);
            } else {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "[ERROR] ID harus angka.\n";
            }
        } else if (pilihan == 3) {
            tampilkanManifest();
        } else if (pilihan == 4) {
            prosesPengiriman();
        } else if (pilihan == 5) {
            string idTrx;
            cout << "Masukkan ID Transaksi (misal TRX-01): ";
            getline(cin, idTrx);
            cariRiwayatTransaksi(idTrx);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}
