#include <iostream>
#include <string>

using namespace std;


// 1. STRUKTUR DATA LINEAR: QUEUE (ANTRIAN)

struct Pasien { int id; string nama; string penyakit; Pasien* next; };
struct Antrian { Pasien* front; Pasien* rear; };

void initAntrian(Antrian& q) { q.front = NULL; q.rear = NULL; }
bool isEmpty(Antrian q) { return q.front == NULL; }

void enqueue(Antrian& q, int id, string nama, string penyakit) {
    Pasien* baru = new Pasien();
    baru->id = id; baru->nama = nama; baru->penyakit = penyakit; baru->next = NULL;
    if (isEmpty(q)) { q.front = baru; q.rear = baru; }
    else { q.rear->next = baru; q.rear = baru; }
    cout << "Pasien " << nama << " berhasil masuk antrian.\n";
}

void dequeue(Antrian& q) {
    if (isEmpty(q)) { cout << "Antrian kosong!\n"; return; }
    Pasien* temp = q.front;
    cout << "Memanggil Pasien: " << temp->nama << " (ID: " << temp->id << ")\n";
    q.front = q.front->next;
    if (q.front == NULL) q.rear = NULL;
    delete temp;
}

void tampilkanAntrian(Antrian q) {
    if (isEmpty(q)) { cout << "Antrian kosong.\n"; return; }
    Pasien* curr = q.front;
    cout << "--- Daftar Antrian ---\n";
    while (curr != NULL) {
        cout << "[ID: " << curr->id << "] " << curr->nama << " - " << curr->penyakit << "\n";
        curr = curr->next;
    }
    cout << "----------------------\n";
}


// 2. STRUKTUR DATA NON-LINEAR: GRAPH (RUANGAN)

struct NodeTetangga {
    int idRuangan;
    NodeTetangga* next;
};

struct NodeRuangan {
    int id;
    string nama;
    NodeTetangga* daftarTetangga;
    NodeRuangan* next;
};

struct Graf { NodeRuangan* head; };

void initGraf(Graf& g) { g.head = NULL; }

void tambahRuangan(Graf& g, int id, string nama) {
    NodeRuangan* baru = new NodeRuangan();
    baru->id = id; baru->nama = nama; baru->daftarTetangga = NULL;
    baru->next = g.head; g.head = baru;
    cout << "Ruangan " << nama << " berhasil ditambahkan.\n";
}

void tambahJalur(Graf& g, int idAsal, int idTujuan) {
    NodeRuangan* curr = g.head;
    while (curr != NULL && curr->id != idAsal) curr = curr->next;
    if (curr != NULL) {
        NodeTetangga* tetanggaBaru = new NodeTetangga();
        tetanggaBaru->idRuangan = idTujuan;
        tetanggaBaru->next = curr->daftarTetangga;
        curr->daftarTetangga = tetanggaBaru;
        cout << "Jalur dari " << curr->nama << " ke ID " << idTujuan << " ditambahkan.\n";
    } else {
        cout << "Ruangan asal tidak ditemukan!\n";
    }
}

void tampilkanPetaRuangan(Graf g) {
    NodeRuangan* curr = g.head;
    cout << "--- Peta Koneksi Ruangan ---\n";
    while (curr != NULL) {
        cout << curr->nama << " terhubung ke: ";
        NodeTetangga* tetangga = curr->daftarTetangga;
        if (tetangga == NULL) cout << "Tidak ada";
        while (tetangga != NULL) { cout << tetangga->idRuangan << " "; tetangga = tetangga->next; }
        cout << "\n";
        curr = curr->next;
    }
    cout << "----------------------------\n";
}

// untuk testing Graph
int main() {
    Graf petaRumahSakit;
    initGraf(petaRumahSakit);

    tambahRuangan(petaRumahSakit, 1, "Reception");
    tambahRuangan(petaRumahSakit, 2, "GP Office");
    tambahRuangan(petaRumahSakit, 3, "Pharmacy");
    tambahJalur(petaRumahSakit, 1, 2);
    tambahJalur(petaRumahSakit, 2, 3);
    tampilkanPetaRuangan(petaRumahSakit);

    return 0;
}
