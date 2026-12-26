#include <iostream>
#include <string>

using namespace std;


// 1. STRUKTUR DATA LINEAR: QUEUE (ANTRIAN)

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

// untuk menghitung jumlah pasien dalam antrian
int hitungJumlahAntrian(Antrian q) {
    int count = 0;
    Pasien* curr = q.front;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

// mencari pasien berdasarkan nama
bool cariPasienByName(Antrian q, string nama) {
    Pasien* curr = q.front;
    while (curr != NULL) {
        if (curr->nama == nama) {
            return true;
        }
        curr = curr->next;
    }
    return false;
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

struct Graf {
    NodeRuangan* head;
};

void initGraf(Graf& g) {
    g.head = NULL;
}

void tambahRuangan(Graf& g, int id, string nama) {
    NodeRuangan* baru = new NodeRuangan();
    baru->id = id;
    baru->nama = nama;
    baru->daftarTetangga = NULL;
    baru->next = g.head;
    g.head = baru;
    cout << "Ruangan " << nama << " berhasil ditambahkan.\n";
}

void tambahJalur(Graf& g, int idAsal, int idTujuan) {
    NodeRuangan* curr = g.head;
    while (curr != NULL && curr->id != idAsal) {
        curr = curr->next;
    }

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
        while (tetangga != NULL) {
            cout << tetangga->idRuangan << " ";
            tetangga = tetangga->next;
        }
        cout << "\n";
        curr = curr->next;
    }
    cout << "----------------------------\n";
}

// mengecek apakah dua ruangan terhubung
bool cekKoneksi(Graf g, int idAsal, int idTujuan) {
    NodeRuangan* curr = g.head;
    while (curr != NULL && curr->id != idAsal) {
        curr = curr->next;
    }

    if (curr == NULL) return false;

    NodeTetangga* tetangga = curr->daftarTetangga;
    while (tetangga != NULL) {
        if (tetangga->idRuangan == idTujuan) {
            return true;
        }
        tetangga = tetangga->next;
    }
    return false;
}

// menampikan ruangan yang terhubung dengan ruangan tertentu
void tampilkanTetanggaRuangan(Graf g, int idRuangan) {
    NodeRuangan* curr = g.head;
    while (curr != NULL && curr->id != idRuangan) {
        curr = curr->next;
    }

    if (curr == NULL) {
        cout << "Ruangan tidak ditemukan.\n";
        return;
    }

    cout << "Ruangan yang terhubung dengan " << curr->nama << ":\n";
    NodeTetangga* tetangga = curr->daftarTetangga;
    if (tetangga == NULL) {
        cout << "Tidak ada ruangan yang terhubung langsung.\n";
        return;
    }
    while (tetangga != NULL) {
        cout << "- ID Ruangan: " << tetangga->idRuangan << "\n";
        tetangga = tetangga->next;
    }
}

// 3. MAIN PROGRAM (MENU INTERAKTIF)

int main() {
    Antrian antrianPasien;
    initAntrian(antrianPasien);

    Graf petaRumahSakit;
    initGraf(petaRumahSakit);

    int pilihan;
    do {
        cout << "\n=== TWO POINT HOSPITAL SIMULATOR ===\n";
        cout << "1. Tambah Ruangan (Graph)\n";
        cout << "2. Tambah Jalur Antar Ruangan (Graph)\n";
        cout << "3. Tambah Pasien Baru (Queue)\n";
        cout << "4. Panggil Pasien Berikutnya (Queue)\n";
        cout << "5. Lihat Antrian & Peta Ruangan\n";
        cout << "6. Cek Koneksi Antar Ruangan (Subprogram Graph)\n";
        cout << "7. Cari Pasien Berdasarkan Nama (Subprogram Queue)\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
            int id;
            string nama;
            cout << "ID Ruangan: ";
            cin >> id;
            cout << "Nama Ruangan: ";
            cin.ignore();
            getline(cin, nama);
            tambahRuangan(petaRumahSakit, id, nama);
        }
        else if (pilihan == 2) {
            int asal, tujuan;
            cout << "ID Ruangan Asal: ";
            cin >> asal;
            cout << "ID Ruangan Tujuan: ";
            cin >> tujuan;
            tambahJalur(petaRumahSakit, asal, tujuan);
        }
        else if (pilihan == 3) {
            int id;
            string nama, penyakit;
            cout << "ID Pasien: ";
            cin >> id;
            cout << "Nama Pasien: ";
            cin.ignore();
            getline(cin, nama);
            cout << "Keluhan/Penyakit: ";
            getline(cin, penyakit);
            enqueue(antrianPasien, id, nama, penyakit);
        }
        else if (pilihan == 4) {
            dequeue(antrianPasien);
        }
        else if (pilihan == 5) {
            cout << "\n[Jumlah Pasien dalam Antrian]: " << hitungJumlahAntrian(antrianPasien) << " pasien\n";
            tampilkanAntrian(antrianPasien);
            tampilkanPetaRuangan(petaRumahSakit);
        }
        else if (pilihan == 6) {
            int idA, idB;
            cout << "Cek koneksi dari ID Ruangan: ";
            cin >> idA;
            cout << "Ke ID Ruangan: ";
            cin >> idB;
            if (cekKoneksi(petaRumahSakit, idA, idB)) {
                cout << "-> Terhubung! Pasien bisa dipindahkan.\n";
            } else {
                cout << "-> Tidak terhubung! Pasien tidak bisa dipindahkan langsung.\n";
            }
        }
        else if (pilihan == 7) {
            string nama;
            cout << "Masukkan nama pasien yang dicari: ";
            cin.ignore();
            getline(cin, nama);
            if (cariPasienByName(antrianPasien, nama)) {
                cout << "Pasien " << nama << " ditemukan dalam antrian.\n";
            } else {
                cout << "Pasien " << nama << " tidak ditemukan dalam antrian.\n";
            }
        }
    } while (pilihan != 0);

    cout << "Program selesai. Terima kasih!\n";
    return 0;
}
