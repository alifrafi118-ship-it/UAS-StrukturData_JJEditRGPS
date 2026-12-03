#ifndef GRAF_DISTRIBUSI_H
#define GRAF_DISTRIBUSI_H

void initGraf();
void tambahJalur(int asal, int tujuan, int berat);
void tampilkanBFS(int start);
void tampilkanDFS(int start);
int hitungShortestPath(int tujuan, bool cetakRute);
void tampilkanMST();

#endif