#include <cctype>
#include <iomanip>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <vector>

using namespace std;

// Struktur Data & Konstanta Global (ALIF)
const int JUMLAH_KOTA = 10;
const int TARIF_PER_KM = 4000;
const int HASH_SIZE = 23;
const int TAK_TERHUBUNG = 1000000000;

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

// Hash Table Paket (Daffa)
struct NodePaket {
    Paket data;
    NodePaket *next;
};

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

vector<Paket> ambilSemuaPaket() {
    vector<Paket> hasil;
    hasil.reserve(urutanPaket.size());

    for (NodePaket *node : urutanPaket) {
        hasil.push_back(node->data);
    }
    return hasil;
}

// Sorting Paket (liandy)
static void tampilkanTabelPaket(const vector<Paket> &daftarPaket) {
    if (daftarPaket.empty()) {
        cout << "\nBelum ada data paket yang tersedia.\n";
        return;
    }

    cout << "\n";
    cout << string(86, '=') << "\n";
    cout << left
         << setw(8)  << "ID"
         << setw(38) << "Nama Barang"
         << setw(16) << "Kategori"
         << right << setw(18) << "Biaya Dasar (Rp)" << "\n";
    cout << string(86, '-') << "\n";

    for (const Paket &paket : daftarPaket) {
        cout << left
             << setw(8)  << paket.id
             << setw(38) << paket.namaBarang
             << setw(16) << paket.kategori
             << right << setw(18) << paket.biayaDasar << "\n";
    }

    cout << string(86, '=') << "\n";
    cout << "Jumlah paket: " << daftarPaket.size() << "\n";
}

static void selectionSortKategori(vector<Paket> &daftarPaket) {
    int n = static_cast<int>(daftarPaket.size());

    for (int i = 0; i < n - 1; i++) {
        int indeksTerkecil = i;

        for (int j = i + 1; j < n; j++) {
            bool kategoriLebihAwal =
                daftarPaket[j].kategori < daftarPaket[indeksTerkecil].kategori;

            bool kategoriSamaNamaLebihAwal =
                daftarPaket[j].kategori == daftarPaket[indeksTerkecil].kategori &&
                daftarPaket[j].namaBarang < daftarPaket[indeksTerkecil].namaBarang;

            if (kategoriLebihAwal || kategoriSamaNamaLebihAwal) {
                indeksTerkecil = j;
            }
        }

        if (indeksTerkecil != i) {
            Paket sementara = daftarPaket[i];
            daftarPaket[i] = daftarPaket[indeksTerkecil];
            daftarPaket[indeksTerkecil] = sementara;
        }
    }
}

static void selectionSortBiaya(vector<Paket> &daftarPaket, bool ascending) {
    int n = static_cast<int>(daftarPaket.size());

    for (int i = 0; i < n - 1; i++) {
        int indeksTerpilih = i;

        for (int j = i + 1; j < n; j++) {
            bool perluDitukar = false;

            if (ascending) {
                perluDitukar =
                    daftarPaket[j].biayaDasar <
                    daftarPaket[indeksTerpilih].biayaDasar;
            } else {
                perluDitukar =
                    daftarPaket[j].biayaDasar >
                    daftarPaket[indeksTerpilih].biayaDasar;
            }

            if (daftarPaket[j].biayaDasar ==
                    daftarPaket[indeksTerpilih].biayaDasar &&
                daftarPaket[j].id < daftarPaket[indeksTerpilih].id) {
                perluDitukar = true;
            }

            if (perluDitukar) {
                indeksTerpilih = j;
            }
        }

        if (indeksTerpilih != i) {
            Paket sementara = daftarPaket[i];
            daftarPaket[i] = daftarPaket[indeksTerpilih];
            daftarPaket[indeksTerpilih] = sementara;
        }
    }
}

void menuSorting() {
    int pilihan;

    do {
        cout << "\n========================================\n";
        cout << "           MENU SORTING PAKET\n";
        cout << "========================================\n";
        cout << "1. Urutkan kategori (A-Z)\n";
        cout << "2. Urutkan biaya (Ascending)\n";
        cout << "3. Urutkan biaya (Descending)\n";
        cout << "0. Kembali ke menu utama\n";
        cout << "----------------------------------------\n";
        cout << "Pilih menu: ";

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus berupa angka. Silakan coba lagi.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 0) {
            cout << "Kembali ke menu utama.\n";
            break;
        }

        if (pilihan < 0 || pilihan > 3) {
            cout << "Pilihan tidak valid. Silakan pilih 0 sampai 3.\n";
            continue;
        }

        vector<Paket> daftarPaket = ambilSemuaPaket();

        if (daftarPaket.empty()) {
            cout << "Data paket belum tersedia.\n";
            continue;
        }

        switch (pilihan) {
            case 1:
                selectionSortKategori(daftarPaket);
                cout << "\nHASIL SORTING KATEGORI A-Z\n";
                break;

            case 2:
                selectionSortBiaya(daftarPaket, true);
                cout << "\nHASIL SORTING BIAYA ASCENDING\n";
                break;

            case 3:
                selectionSortBiaya(daftarPaket, false);
                cout << "\nHASIL SORTING BIAYA DESCENDING\n";
                break;
        }

        tampilkanTabelPaket(daftarPaket);

        cout << "\nTekan Enter untuk melanjutkan...";
        cin.get();

    } while (true);
}

// Searching Paket (Riko)
static string keHurufKecil(string s) {
    for (char& c : s)
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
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

        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Input harus berupa angka.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (pilihan == 1) {
            string keyword;
            cout << "  Masukkan nama barang: ";
            getline(cin, keyword);
            tampilkan(cariBerdasarkanNama(data, keyword));
        } else if (pilihan == 2) {
            int minimum, maksimum;
            cout << "  Biaya minimum (Rp): ";
            if (!(cin >> minimum)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "  Input harus berupa angka.\n";
                continue;
            }
            cout << "  Biaya maksimum (Rp): ";
            if (!(cin >> maksimum)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "  Input harus berupa angka.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            tampilkan(cariBerdasarkanRentangBiaya(data, minimum, maksimum));
        } else if (pilihan != 0) {
            cout << "  Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// Graf Distribusi (ALIF)
static int matriks[JUMLAH_KOTA][JUMLAH_KOTA];

static bool kotaValid(int kota) {
    return kota >= 0 && kota < JUMLAH_KOTA;
}

void tambahJalur(int asal, int tujuan, int berat) {
    if (!kotaValid(asal) || !kotaValid(tujuan) || asal == tujuan || berat <= 0) {
        return;
    }
    matriks[asal][tujuan] = berat;
    matriks[tujuan][asal] = berat;
}

void initGraf() {
    for (int i = 0; i < JUMLAH_KOTA; i++) {
        for (int j = 0; j < JUMLAH_KOTA; j++) {
            matriks[i][j] = 0;
        }
    }

    tambahJalur(0, 1, 4);
    tambahJalur(0, 2, 6);
    tambahJalur(0, 3, 5);
    tambahJalur(1, 4, 7);
    tambahJalur(1, 5, 3);
    tambahJalur(2, 3, 2);
    tambahJalur(2, 6, 8);
    tambahJalur(3, 5, 6);
    tambahJalur(3, 6, 4);
    tambahJalur(4, 7, 5);
    tambahJalur(4, 8, 9);
    tambahJalur(5, 7, 4);
    tambahJalur(5, 9, 10);
    tambahJalur(6, 9, 3);
    tambahJalur(7, 8, 2);
    tambahJalur(8, 9, 6);
}

void tampilkanBFS(int start) {
    if (!kotaValid(start)) {
        cout << "Titik awal tidak valid." << endl;
        return;
    }

    bool dikunjungi[JUMLAH_KOTA] = {false};
    queue<int> antrian;

    dikunjungi[start] = true;
    antrian.push(start);

    cout << "Urutan BFS dari Titik " << start << ": ";
    bool pertama = true;

    while (!antrian.empty()) {
        int sekarang = antrian.front();
        antrian.pop();

        if (!pertama) {
            cout << " -> ";
        }
        cout << sekarang;
        pertama = false;

        for (int tetangga = 0; tetangga < JUMLAH_KOTA; tetangga++) {
            if (matriks[sekarang][tetangga] > 0 && !dikunjungi[tetangga]) {
                dikunjungi[tetangga] = true;
                antrian.push(tetangga);
            }
        }
    }
    cout << endl;
}

static void dfsRekursif(int sekarang, bool dikunjungi[], bool &pertama) {
    dikunjungi[sekarang] = true;

    if (!pertama) {
        cout << " -> ";
    }
    cout << sekarang;
    pertama = false;

    for (int tetangga = 0; tetangga < JUMLAH_KOTA; tetangga++) {
        if (matriks[sekarang][tetangga] > 0 && !dikunjungi[tetangga]) {
            dfsRekursif(tetangga, dikunjungi, pertama);
        }
    }
}

void tampilkanDFS(int start) {
    if (!kotaValid(start)) {
        cout << "Titik awal tidak valid." << endl;
        return;
    }

    bool dikunjungi[JUMLAH_KOTA] = {false};
    bool pertama = true;

    cout << "Urutan DFS dari Titik " << start << ": ";
    dfsRekursif(start, dikunjungi, pertama);
    cout << endl;
}

int hitungShortestPath(int tujuan, bool cetakRute) {
    if (!kotaValid(tujuan)) {
        if (cetakRute) {
            cout << "Titik tujuan tidak valid." << endl;
        }
        return -1;
    }

    int jarak[JUMLAH_KOTA];
    int asalSebelumnya[JUMLAH_KOTA];
    bool selesai[JUMLAH_KOTA];

    for (int i = 0; i < JUMLAH_KOTA; i++) {
        jarak[i] = TAK_TERHUBUNG;
        asalSebelumnya[i] = -1;
        selesai[i] = false;
    }
    jarak[0] = 0;

    for (int langkah = 0; langkah < JUMLAH_KOTA; langkah++) {
        int terdekat = -1;
        for (int i = 0; i < JUMLAH_KOTA; i++) {
            if (!selesai[i] && (terdekat == -1 || jarak[i] < jarak[terdekat])) {
                terdekat = i;
            }
        }

        if (terdekat == -1 || jarak[terdekat] == TAK_TERHUBUNG) {
            break;
        }

        selesai[terdekat] = true;

        for (int tetangga = 0; tetangga < JUMLAH_KOTA; tetangga++) {
            if (matriks[terdekat][tetangga] > 0 && !selesai[tetangga]) {
                int jarakBaru = jarak[terdekat] + matriks[terdekat][tetangga];
                if (jarakBaru < jarak[tetangga]) {
                    jarak[tetangga] = jarakBaru;
                    asalSebelumnya[tetangga] = terdekat;
                }
            }
        }
    }

    if (jarak[tujuan] == TAK_TERHUBUNG) {
        if (cetakRute) {
            cout << "Titik " << tujuan << " tidak terjangkau dari Gudang Pusat." << endl;
        }
        return -1;
    }

    if (cetakRute) {
        vector<int> rute;
        for (int kota = tujuan; kota != -1; kota = asalSebelumnya[kota]) {
            rute.push_back(kota);
        }

        cout << "Rute terpendek : ";
        for (int i = (int)rute.size() - 1; i >= 0; i--) {
            cout << rute[i];
            if (i > 0) {
                cout << " -> ";
            }
        }
        cout << endl;
        cout << "Total jarak    : " << jarak[tujuan] << " km" << endl;
        cout << "Ongkos kirim   : Rp " << jarak[tujuan] * TARIF_PER_KM << endl;
    }

    return jarak[tujuan];
}

void tampilkanMST() {
    bool masukPohon[JUMLAH_KOTA] = {false};
    int bobotTerkecil[JUMLAH_KOTA];
    int asalTerdekat[JUMLAH_KOTA];

    for (int i = 0; i < JUMLAH_KOTA; i++) {
        bobotTerkecil[i] = TAK_TERHUBUNG;
        asalTerdekat[i] = -1;
    }
    bobotTerkecil[0] = 0;

    vector<Edge> sisiTerpilih;
    int totalJarak = 0;

    for (int langkah = 0; langkah < JUMLAH_KOTA; langkah++) {
        int terpilih = -1;
        for (int i = 0; i < JUMLAH_KOTA; i++) {
            if (!masukPohon[i] && (terpilih == -1 || bobotTerkecil[i] < bobotTerkecil[terpilih])) {
                terpilih = i;
            }
        }

        if (terpilih == -1 || bobotTerkecil[terpilih] == TAK_TERHUBUNG) {
            break;
        }

        masukPohon[terpilih] = true;

        if (asalTerdekat[terpilih] != -1) {
            Edge sisi;
            sisi.asal = asalTerdekat[terpilih];
            sisi.tujuan = terpilih;
            sisi.berat = bobotTerkecil[terpilih];
            sisiTerpilih.push_back(sisi);
            totalJarak += sisi.berat;
        }

        for (int tetangga = 0; tetangga < JUMLAH_KOTA; tetangga++) {
            if (matriks[terpilih][tetangga] > 0 && !masukPohon[tetangga] &&
                matriks[terpilih][tetangga] < bobotTerkecil[tetangga]) {
                bobotTerkecil[tetangga] = matriks[terpilih][tetangga];
                asalTerdekat[tetangga] = terpilih;
            }
        }
    }

    cout << "Sisi jalur utama terpilih (Minimum Spanning Tree - Prim):" << endl;
    for (size_t i = 0; i < sisiTerpilih.size(); i++) {
        cout << i + 1 << ". " << sisiTerpilih[i].asal << " - " << sisiTerpilih[i].tujuan
             << " : " << sisiTerpilih[i].berat << " km" << endl;
    }
    cout << "Total jarak minimum: " << totalJarak << " km" << endl;
}

// Manifest & Riwayat Transaksi (Fauzi)
struct NodeRiwayat {
    Transaksi data;
    NodeRiwayat* next;
};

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

// Program Utama & Menu (ALIF)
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

    bersihkanHashTableRiwayat();
    return 0;
}