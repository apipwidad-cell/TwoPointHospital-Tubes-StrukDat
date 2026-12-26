#include <iostream>
#include <string>

using namespace std;

struct Pasien {
    int id;
    string nama;
    string penyakit;
    Pasien* next;
};

struct Antrian {
    Pasien* front;
    Pasien* rear;
};

void initAntrian(Antrian& q) {
    q.front = NULL;
    q.rear = NULL;
}

bool isEmpty(Antrian q) {
    return q.front == NULL;
}

void enqueue(Antrian& q, int id, string nama, string penyakit) {
    Pasien* baru = new Pasien();
    baru->id = id;
    baru->nama = nama;
    baru->penyakit = penyakit;
    baru->next = NULL;

    if (isEmpty(q)) {
        q.front = baru;
        q.rear = baru;
    } else {
        q.rear->next = baru;
        q.rear = baru;
    }
    cout << "Pasien " << nama << " berhasil masuk antrian.\n";
}

void dequeue(Antrian& q) {
    if (isEmpty(q)) {
        cout << "Antrian kosong!\n";
        return;
    }
    Pasien* temp = q.front;
    cout << "Memanggil Pasien: " << temp->nama << " (ID: " << temp->id << ")\n";
    q.front = q.front->next;
    if (q.front == NULL) {
        q.rear = NULL;
    }
    delete temp;
}

void tampilkanAntrian(Antrian q) {
    if (isEmpty(q)) {
        cout << "Antrian kosong.\n";
        return;
    }
    Pasien* curr = q.front;
    cout << "--- Daftar Antrian ---\n";
    while (curr != NULL) {
        cout << "[ID: " << curr->id << "] " << curr->nama << " - " << curr->penyakit << "\n";
        curr = curr->next;
    }
    cout << "----------------------\n";
}

int main() {
    Antrian antrianPasien;
    initAntrian(antrianPasien);

    enqueue(antrianPasien, 1, "Budi", "Demam");
    enqueue(antrianPasien, 2, "Siti", "Batuk");
    tampilkanAntrian(antrianPasien);
    dequeue(antrianPasien);

    return 0;
}
