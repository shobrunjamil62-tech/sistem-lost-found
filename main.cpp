// ============================================================
//  main.cpp
//  Program utama (menu) - Lost & Found Kampus, Versi Final (100%)
//  Dibuat oleh : Balqis, Jamil
//
//  Kompilasi: g++ main.cpp lostfound.cpp -o lostfound
// ============================================================
#include <iostream>
#include <string>
#include <cstdlib>
#include "lostfound.h"
using namespace std;

// ---------------- Helper input ----------------
string bacaStr(const string& prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) {              // input habis (Ctrl+D / Ctrl+Z)
        cout << "\n  Input berakhir, program ditutup.\n";
        hapusSemua();
        exit(0);
    }
    return s;
}

// string tidak boleh kosong
string bacaStrWajib(const string& prompt) {
    while (true) {
        string s = bacaStr(prompt);
        if (!s.empty()) return s;
        cout << "  Isian tidak boleh kosong!\n";
    }
}

int bacaInt(const string& prompt) {
    while (true) {
        string s = bacaStr(prompt);
        try {
            size_t pos;
            int v = stoi(s, &pos);
            if (pos == s.size()) return v;
        } catch (...) {}
        cout << "  Input harus berupa bilangan bulat (maks 2147483647)!\n";
    }
}

// bilangan bulat positif (NIM / ID barang)
int bacaIntPositif(const string& prompt) {
    while (true) {
        int v = bacaInt(prompt);
        if (v > 0) return v;
        cout << "  Nilai harus lebih dari 0!\n";
    }
}

// bilangan bulat besar (untuk NIM 12 digit)
long long bacaLL(const string& prompt) {
    while (true) {
        string s = bacaStr(prompt);
        try {
            size_t pos;
            long long v = stoll(s, &pos);
            if (pos == s.size()) return v;
        } catch (...) {}
        cout << "  Input harus berupa angka!\n";
    }
}

long long bacaNIM(const string& prompt) {
    while (true) {
        long long v = bacaLL(prompt);
        if (nimValid(v)) return v;
        cout << "  NIM harus 12 digit angka!\n";
    }
}

string bacaStatus() {
    while (true) {
        string s = toLower(bacaStrWajib("Status (hilang/ditemukan/diklaim): "));
        if (statusValid(s)) return s;
        cout << "  Status harus: hilang, ditemukan, atau diklaim!\n";
    }
}

string bacaJenis() {
    while (true) {
        string s = toLower(bacaStrWajib("Jenis (kehilangan/penemuan/klaim): "));
        if (jenisValid(s)) return s;
        cout << "  Jenis harus: kehilangan, penemuan, atau klaim!\n";
    }
}

string bacaTanggal() {
    while (true) {
        string s = bacaStrWajib("Tanggal (dd-mm-yyyy) : ");
        if (tanggalValid(s)) return s;
        cout << "  Tanggal tidak valid! Contoh: 05-12-2026\n";
    }
}

// ---------------- Menu ----------------
void tampilMenu() {
    cout << "\n============== LOST & FOUND KAMPUS (Final) ==============\n"
         << " --- Insert ---\n"
         << "  1. Tambah pelapor (parent)\n"
         << "  2. Tambah barang (child)\n"
         << "  3. Buat laporan / relasi pelapor-barang\n"
         << " --- Delete ---\n"
         << "  4. Hapus pelapor\n"
         << "  5. Hapus barang\n"
         << "  6. Hapus relasi pelapor-barang\n"
         << " --- Find ---\n"
         << "  7. Cari pelapor berdasarkan NIM\n"
         << "  8. Cari barang berdasarkan ID\n"
         << "  9. Cari relasi pelapor-barang\n"
         << " --- Tampil ---\n"
         << " 10. Tampilkan semua pelapor\n"
         << " 11. Tampilkan semua barang\n"
         << " 12. Tampilkan barang dari pelapor tertentu\n"
         << " 13. Tampilkan setiap pelapor beserta barangnya\n"
         << " 14. Tampilkan setiap barang beserta pelapornya\n"
         << " 15. Tampilkan pelapor dari barang tertentu\n"
         << " --- Hitung ---\n"
         << " 16. Hitung relasi setiap pelapor\n"
         << " 17. Hitung relasi barang tertentu\n"
         << " 18. Hitung barang yang tidak punya relasi\n"
         << " --- Edit ---\n"
         << " 19. Edit relasi (ganti barang dari pelapor)\n"
         << "  0. Keluar\n"
         << "=========================================================\n";
}

int main() {
    int pilih;
    do {
        tampilMenu();
        pilih = bacaInt("Pilih menu: ");
        cout << "\n";
        switch (pilih) {
        case 1: {                                                    // a
            long long nim = bacaNIM("NIM (12 digit) : ");
            if (findParent(nim)) { cout << "  Gagal: NIM sudah ada.\n"; break; }
            string nama  = bacaStrWajib("Nama      : ");
            string prodi = bacaStrWajib("Prodi     : ");
            string hp    = bacaStrWajib("No HP     : ");
            cout << (insertParent(nim, nama, prodi, hp)
                         ? "  Pelapor ditambahkan.\n"
                         : "  Gagal: NIM sudah ada.\n");
            break;
        }
        case 2: {                                                    // b
            int id = bacaIntPositif("ID Barang   : ");
            if (findChild(id)) { cout << "  Gagal: ID sudah ada.\n"; break; }
            string nama = bacaStrWajib("Nama Barang : ");
            string kat  = bacaStrWajib("Kategori    : ");
            string lok  = bacaStrWajib("Lokasi      : ");
            string tgl  = bacaTanggal();
            string st   = bacaStatus();
            cout << (insertChild(id, nama, kat, lok, tgl, st)
                         ? "  Barang ditambahkan.\n"
                         : "  Gagal: ID sudah ada.\n");
            break;
        }
        case 3: {                                                    // c
            adrParent p = findParent(bacaNIM("NIM pelapor : "));
            if (!p) { cout << "  Pelapor tidak ditemukan.\n"; break; }
            adrChild c = findChild(bacaIntPositif("ID barang   : "));
            if (!c) { cout << "  Barang tidak ditemukan.\n"; break; }
            string j = bacaJenis();
            cout << (insertRelasi(p, c, j) ? "  Relasi dibuat.\n"
                                           : "  Gagal: relasi sudah ada.\n");
            break;
        }
        case 4: {                                                    // d
            long long nim = bacaNIM("NIM pelapor yang dihapus : ");
            cout << (deleteParent(nim)
                         ? "  Pelapor dan seluruh relasinya dihapus.\n"
                         : "  Pelapor tidak ditemukan.\n");
            break;
        }
        case 5: {                                                    // e
            int id = bacaIntPositif("ID barang yang dihapus : ");
            cout << (deleteChild(id)
                         ? "  Barang dan relasi yang menunjuknya dihapus.\n"
                         : "  Barang tidak ditemukan.\n");
            break;
        }
        case 6: {                                                    // f
            adrParent p = findParent(bacaNIM("NIM pelapor : "));
            if (!p) { cout << "  Pelapor tidak ditemukan.\n"; break; }
            adrChild c = findChild(bacaIntPositif("ID barang   : "));
            if (!c) { cout << "  Barang tidak ditemukan.\n"; break; }
            cout << (deleteRelasi(p, c) ? "  Relasi dihapus.\n"
                                        : "  Relasi tidak ada.\n");
            break;
        }
        case 7: {                                                    // g
            adrParent p = findParent(bacaNIM("NIM : "));
            if (p) cetakParent(p); else cout << "  Tidak ditemukan.\n";
            break;
        }
        case 8: {                                                    // h
            adrChild c = findChild(bacaIntPositif("ID barang : "));
            if (c) cetakChild(c); else cout << "  Tidak ditemukan.\n";
            break;
        }
        case 9: {                                                    // i
            adrParent p = findParent(bacaNIM("NIM pelapor : "));
            if (!p) { cout << "  Pelapor tidak ditemukan.\n"; break; }
            adrChild c = findChild(bacaIntPositif("ID barang   : "));
            if (!c) { cout << "  Barang tidak ditemukan.\n"; break; }
            adrRelasi r = findRelasi(p, c);
            if (r) cout << "  Relasi ADA, jenis: " << r->jenisLaporan << "\n";
            else cout << "  Relasi TIDAK ada.\n";
            break;
        }
        case 10: showAllParent(); break;                             // j
        case 11: showAllChild(); break;                              // k
        case 12: {                                                   // l
            adrParent p = findParent(bacaNIM("NIM pelapor : "));
            if (p) showChildDariParent(p);
            else cout << "  Pelapor tidak ditemukan.\n";
            break;
        }
        case 13: showAllParentDenganChild(); break;                  // m
        case 14: showAllChildDenganParent(); break;                  // n
        case 15: {                                                   // o
            adrChild c = findChild(bacaIntPositif("ID barang : "));
            if (c) showParentDariChild(c);
            else cout << "  Barang tidak ditemukan.\n";
            break;
        }
        case 16: hitungRelasiParent(); break;                        // p
        case 17: {                                                   // q
            adrChild c = findChild(bacaIntPositif("ID barang : "));
            if (c) cout << "  Barang " << c->idBarang << " dimiliki "
                        << hitungRelasiChild(c) << " pelapor.\n";
            else cout << "  Barang tidak ditemukan.\n";
            break;
        }
        case 18:                                                     // r
            cout << "  Barang tanpa relasi: " << hitungChildTanpaRelasi() << "\n";
            break;
        case 19: {                                                   // s
            adrParent p = findParent(bacaNIM("NIM pelapor : "));
            if (!p) { cout << "  Pelapor tidak ditemukan.\n"; break; }
            adrChild lama = findChild(bacaIntPositif("ID barang lama : "));
            if (!lama) { cout << "  Barang lama tidak ditemukan.\n"; break; }
            if (!findRelasi(p, lama)) {
                cout << "  Pelapor tidak punya relasi ke barang lama.\n"; break;
            }
            adrChild baru = findChild(bacaIntPositif("ID barang baru : "));
            if (!baru) { cout << "  Barang baru tidak ditemukan.\n"; break; }
            cout << (editRelasi(p, lama, baru)
                         ? "  Relasi berhasil diganti.\n"
                         : "  Gagal: pelapor sudah berelasi dengan barang baru.\n");
            break;
        }
        case 0: cout << "Terima kasih!\n"; break;
        default: cout << "  Menu tidak valid.\n";
        }
    } while (pilih != 0);
    hapusSemua();
    return 0;
}
