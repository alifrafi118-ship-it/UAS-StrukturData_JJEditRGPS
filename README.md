## Nama Kelompok
**JJ Edit RGPS**

## Anggota Kelompok
1. **Muhammad Alif Rafi** – 251401003
2. **Daffa Fadhillah Reika** – 251401093
3. **Fauzi Maalik Sihombing** – 251401120
4. **Teguh Liandy** – 251401111
5. **Frederico Manuel Sembiring** – 251401123

## Deskripsi Program
**Sistem Manajemen Logistik & Distribusi Paket** adalah aplikasi konsol berbasis bahasa C++ yang dirancang untuk mengelola operasional pengiriman barang dari Gudang Pusat (Titik 0) menuju sembilan kota cabang/tujuan (Titik 1–9). Program ini mengintegrasikan berbagai struktur data dan algoritma fundamental ke dalam satu alur kerja logistik terpadu, meliputi:

* **Pengurutan Daftar Paket (*Sorting*):** Mengurutkan daftar paket berdasarkan kategori (A–Z) maupun biaya dasar (Ascending dan Descending) menggunakan algoritma *Selection Sort* manual.
* **Penyimpanan & Pencarian Cepat (*Hash Table*):** Menyimpan data 20 paket awal (ID 101–120) menggunakan struktur *Hash Table* dengan metode *Separate Chaining* untuk pencarian detail paket berdasarkan ID resi secara instan.
* **Pencarian Data Paket (*Searching*):** Mencari paket berdasarkan kata kunci nama barang (*case-insensitive*) maupun rentang biaya pengiriman menggunakan *Linear Search*.
* **Manajemen Manifest Kurir & Riwayat Transaksi:** Mengelola daftar muatan paket per kloter pengiriman dengan validasi status paket, menghitung total biaya pengiriman secara otomatis (`Total Biaya Dasar + Ongkos Jarak`), serta menyimpan bukti pengiriman (`TRX-01`, dst.) ke dalam *Hash Table* Riwayat Transaksi.
* **Pemetaan & Optimasi Jaringan Distribusi (*Graph*):** Merepresentasikan jaringan 10 titik dan 16 jalur distribusi menggunakan *Adjacency Matrix* tak berarah berbobot untuk:
  * Simulasi penelusuran cabang menggunakan **Breadth-First Search (BFS)** dan **Depth-First Search (DFS)**.
  * Penentuan rute pengiriman terpendek beserta kalkulasi ongkos kirim (`Rp 4.000/km`) menggunakan **Algoritma Dijkstra**.
  * Perencanaan jalur distribusi utama paling efisien untuk menghubungkan seluruh cabang menggunakan **Minimum Spanning Tree (Algoritma Prim)**.

## Video Presentasi
Tonton penjelasan lengkap dan demonstrasi program pada tautan YouTube berikut:
* **Link Video Presentasi:** https://youtu.be/GLMYEjikM60
