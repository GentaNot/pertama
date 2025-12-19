#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Struktur Data Pasien
struct Pasien {
    int id;
    string nama;
    int umur;
    string keluhan;
    Pasien* next;
};

// Kelas Queue berbasis Linked List
class AntrianPasien {
private:
    Pasien* front;
    Pasien* rear;

public:
    AntrianPasien() {
        front = rear = nullptr;
    }

    void tambahPasien(int id, string nama, int umur, string keluhan) {
        Pasien* baru = new Pasien{id, nama, umur, keluhan, nullptr};

        if (rear == nullptr) {
            front = rear = baru;
        } else {
            rear->next = baru;
            rear = baru;
        }

        cout << "\n✅ Pasien berhasil ditambahkan ke antrian.\n";
    }

    void panggilPasien() {
        if (front == nullptr) {
            cout << "\n⚠️  Antrian kosong. Tidak ada pasien yang dapat dipanggil.\n";
            return;
        }

        Pasien* temp = front;
        cout << "\n🔔 Memanggil pasien: " << temp->nama << " (ID: " << temp->id << ")\n";
        front = front->next;

        if (front == nullptr) rear = nullptr;
        delete temp;
    }

    void tampilkanAntrian() {
        if (front == nullptr) {
            cout << "\n📭 Antrian kosong. Tidak ada data untuk ditampilkan.\n";
            return;
        }

        cout << "\n📋 Daftar Pasien Dalam Antrian:\n";
        cout << left << setw(6) << "ID"
            << setw(20) << "Nama"
            << setw(6) << "Umur"
            << "Keluhan" << endl;
        cout << string(50, '-') << endl;

        Pasien* temp = front;
        while (temp != nullptr) {
            cout << left << setw(6) << temp->id
                << setw(20) << temp->nama
                << setw(6) << temp->umur
                << temp->keluhan << endl;
            temp = temp->next;
        }
    }

    void cariPasien(string namaCari) {
        Pasien* temp = front;
        bool ditemukan = false;

        cout << "\n🔍 Hasil pencarian pasien dengan nama \"" << namaCari << "\":\n";
        while (temp != nullptr) {
            if (temp->nama == namaCari) {
                cout << "✅ Ditemukan: ID: " << temp->id
                << ", Umur: " << temp->umur
                << ", Keluhan: " << temp->keluhan << endl;
                ditemukan = true;
                break;
            }
            temp = temp->next;
        }

        if (!ditemukan) {
            cout << "❌ Pasien tidak ditemukan dalam antrian.\n";
        }
    }

    int hitungJumlah() {
        int jumlah = 0;
        Pasien* temp = front;
        while (temp != nullptr) {
            jumlah++;
            temp = temp->next;
        }
        return jumlah;
    }
};

// Fungsi Menampilkan Menu
void tampilkanMenu() {
    cout << "\n============================================\n";
    cout << "  SISTEM MANAJEMEN ANTRIAN PASIEN KLINIK\n";
    cout << "============================================\n";
    cout << "1. Tambah Pasien ke Antrian\n";
    cout << "2. Panggil Pasien (FIFO)\n";
    cout << "3. Tampilkan Semua Pasien\n";
    cout << "4. Cari Pasien Berdasarkan Nama\n";
    cout << "5. Hitung Jumlah Pasien\n";
    cout << "0. Keluar\n";
    cout << "============================================\n";
    cout << "Pilihan Anda: ";
}

int main() {
    AntrianPasien antrian;
    int pilihan;

    do {
        tampilkanMenu();
        cin >> pilihan;
        cin.ignore(); // menghindari newline tertinggal

        switch (pilihan) {
            case 1: {
                int id, umur;
                string nama, keluhan;
                cout << "\n📝 Tambah Data Pasien:\n";
                cout << "ID Pasien    : "; cin >> id; cin.ignore();
                cout << "Nama         : "; getline(cin, nama);
                cout << "Umur         : "; cin >> umur; cin.ignore();
                cout << "Keluhan      : "; getline(cin, keluhan);
                antrian.tambahPasien(id, nama, umur, keluhan);
                break;
            }
            case 2:
                antrian.panggilPasien();
                break;
            case 3:
                antrian.tampilkanAntrian();
                break;
            case 4: {
                string namaCari;
                cout << "\n🔎 Masukkan nama pasien yang dicari: ";
                getline(cin, namaCari);
                antrian.cariPasien(namaCari);
                break;
            }
            case 5:
                cout << "\n📦 Total jumlah pasien dalam antrian: "
                << antrian.hitungJumlah() << " pasien.\n";
                break;
            case 0:
                cout << "\n👋 Terima kasih! Program selesai.\n";
                break;
            default:
                cout << "\n⚠️  Pilihan tidak valid. Silakan coba lagi.\n";
        }
    } while (pilihan != 0);

    return 0;
}
