# Two Point Hospital - Patient Queue Simulator

## Deskripsi Proyek
Tugas Besar Struktur Data Semester Ganjil 2026/2027.
Replikasi mekanik **Patient Queue** dari game **Two Point Hospital**
dalam bentuk simulasi berbasis console. Program ini mensimulasikan
antrian pasien di rumah sakit serta sistem navigasi antar ruangan.

## Analisis Mekanik Game Sumber
Pada game Two Point Hospital, pasien yang datang ke rumah sakit akan
masuk ke antrian di setiap ruangan (Reception, GP Office, Diagnosis,
Treatment, Pharmacy). Pasien dilayani berdasarkan urutan kedatangan
(FIFO). Selain itu, pasien harus berpindah dari satu ruangan ke
ruangan lain sesuai jalur perawatan penyakitnya.

## Struktur Data yang Digunakan

### 1. Queue (Linear) — Antrian Pasien
- **Tipe:** Singly Linked List berbasis pointer.
- **Justifikasi:** Mekanik antrian bersifat murni FIFO. Pasien yang
  datang lebih dulu harus dipanggil lebih dulu. Queue adalah struktur
  data paling efisien untuk operasi `enqueue` (O(1)) dan `dequeue` (O(1)).

### 2. Graph (Non-Linear) — Koneksi Antar Ruangan
- **Tipe:** Adjacency List berbasis pointer.
- **Justifikasi:** Ruangan rumah sakit saling terhubung dalam bentuk
  jaringan (bukan linear). Graph merepresentasikan `node` (ruangan)
  dan `edge` (jalur perpindahan). Adjacency List dipilih karena jumlah
  koneksi antar ruangan bersifat dinamis dan lebih hemat memori
  dibanding Adjacency Matrix.

## Fitur yang Diimplementasikan

### Operasi Primitif Queue
- `initAntrian()` — inisialisasi antrian kosong
- `isEmpty()` — cek apakah antrian kosong
- `enqueue()` — menambah pasien ke antrian
- `dequeue()` — memanggil pasien pertama
- `tampilkanAntrian()` — traversal seluruh antrian

### Subprogram Tambahan Queue
- `hitungJumlahAntrian()` — menghitung jumlah pasien dalam antrian
- `cariPasienByName()` — mencari pasien berdasarkan nama

### Operasi Primitif Graph
- `initGraf()` — inisialisasi graph kosong
- `tambahRuangan()` — menambah node ruangan
- `tambahJalur()` — menambah edge antar ruangan
- `tampilkanPetaRuangan()` — traversal seluruh graph

### Subprogram Tambahan Graph
- `cekKoneksi()` — validasi apakah dua ruangan terhubung
- `tampilkanTetanggaRuangan()` — menampilkan daftar ruangan tetangga

## Tipe Data Bentukan (ADT)
