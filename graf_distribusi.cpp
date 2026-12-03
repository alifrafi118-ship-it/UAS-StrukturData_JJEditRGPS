#include <iostream>
#include <queue>
#include <vector>
#include "models.h"
#include "graf_distribusi.h"

using namespace std;

const int TAK_TERHUBUNG = 1000000000;

static int matriks[JUMLAH_KOTA][JUMLAH_KOTA];

static bool kotaValid(int kota) {
    return kota >= 0 && kota < JUMLAH_KOTA;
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

void tambahJalur(int asal, int tujuan, int berat) {
    if (!kotaValid(asal) || !kotaValid(tujuan) || asal == tujuan || berat <= 0) {
        return;
    }
    matriks[asal][tujuan] = berat;
    matriks[tujuan][asal] = berat;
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