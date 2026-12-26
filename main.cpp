#include <iostream>
#include <string>

using namespace std;

// ==========================================
// 1. STRUKTUR DATA LINEAR: QUEUE (ANTRIAN)
// ==========================================

// Tipe Data Bentukan Pasien
struct Pasien {
    int id;
    string nama;
    string penyakit;
    Pasien* next;
};

// ADT Queue
struct Antrian {
    Pasien* front;
    Pasien* rear;
};

// Operasi Primitif Queue
void initAntrian(Antrian& q) {
    q.front = NULL;
    q.rear = NULL;
}

// Main minimal agar bisa di-compile
int main() {
    Antrian antrianPasien;
    initAntrian(antrianPasien);
    cout << "Setup awal dan struktur data Queue berhasil dibuat.\n";
    return 0;
}
