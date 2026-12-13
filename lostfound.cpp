// ============================================================
//  lostfound.cpp
//  Implementasi fungsi Multi Linked List Tipe A - Lost & Found Kampus
//  Versi Final (100%)
//  Dibuat oleh : Balqis, Jamil
// ============================================================
#include <iostream>
#include <cctype>
#include "lostfound.h"
using namespace std;

// Penunjuk awal list parent dan list child.
// (List relasi disimpan pada masing-masing parent: firstRelasi)
static adrParent headParent = NULL;
static adrChild  headChild  = NULL;

// ---------------- Akses awal list ----------------
adrParent awalParent() { return headParent; }
adrChild  awalChild()  { return headChild; }

// ---------------- Find (g, h, i) ----------------
adrParent findParent(long long nim) {                                // g
    for (adrParent p = headParent; p != NULL; p = p->next)
        if (p->nim == nim) return p;
    return NULL;
}

adrChild findChild(int id) {                                         // h
    for (adrChild c = headChild; c != NULL; c = c->next)
        if (c->idBarang == id) return c;
    return NULL;
}

adrRelasi findRelasi(adrParent p, adrChild c) {                      // i
    if (p == NULL || c == NULL) return NULL;
    for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next)
        if (r->child == c) return r;
    return NULL;
}

// ---------------- Insert (a, b, c) ----------------
bool insertParent(long long nim, const string& nama, const string& prodi,
                  const string& hp) {                                // a
    if (findParent(nim) != NULL) return false;           // NIM harus unik
    adrParent p = new Pelapor;
    p->nim = nim; p->nama = nama; p->prodi = prodi; p->noHP = hp;
    p->firstRelasi = NULL; p->next = NULL;
    if (headParent == NULL) headParent = p;
    else {
        adrParent q = headParent;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
    return true;
}

bool insertChild(int id, const string& nama, const string& kat,
                 const string& lok, const string& tgl,
                 const string& st) {                                 // b
    if (findChild(id) != NULL) return false;             // ID harus unik
    adrChild c = new Barang;
    c->idBarang = id; c->namaBarang = nama; c->kategori = kat;
    c->lokasi = lok; c->tanggal = tgl; c->status = st; c->next = NULL;
    if (headChild == NULL) headChild = c;
    else {
        adrChild q = headChild;
        while (q->next != NULL) q = q->next;
        q->next = c;
    }
    return true;
}

bool insertRelasi(adrParent p, adrChild c, const string& jenis) {    // c
    if (p == NULL || c == NULL) return false;
    if (findRelasi(p, c) != NULL) return false;          // tidak boleh ganda
    adrRelasi r = new Relasi;
    r->child = c; r->jenisLaporan = jenis; r->next = NULL;
    if (p->firstRelasi == NULL) p->firstRelasi = r;
    else {
        adrRelasi q = p->firstRelasi;
        while (q->next != NULL) q = q->next;
        q->next = r;
    }
    return true;
}

// ---------------- Delete (d, e, f) ----------------
bool deleteRelasi(adrParent p, adrChild c) {                         // f
    if (p == NULL || c == NULL) return false;
    adrRelasi prev = NULL, r = p->firstRelasi;
    while (r != NULL && r->child != c) { prev = r; r = r->next; }
    if (r == NULL) return false;                         // relasi tidak ada
    if (prev == NULL) p->firstRelasi = r->next;          // hapus elemen pertama
    else prev->next = r->next;                           // tengah / terakhir
    delete r;
    return true;
}

bool deleteParent(long long nim) {                                   // d
    adrParent prev = NULL, p = headParent;
    while (p != NULL && p->nim != nim) { prev = p; p = p->next; }
    if (p == NULL) return false;
    while (p->firstRelasi != NULL) {                     // hapus semua relasinya
        adrRelasi r = p->firstRelasi;
        p->firstRelasi = r->next;
        delete r;
    }
    if (prev == NULL) headParent = p->next;
    else prev->next = p->next;
    delete p;
    return true;
}

bool deleteChild(int id) {                                           // e
    adrChild c = findChild(id);
    if (c == NULL) return false;
    // satu child bisa dirujuk banyak parent: putuskan semua relasinya dulu
    for (adrParent p = headParent; p != NULL; p = p->next)
        deleteRelasi(p, c);
    adrChild prev = NULL, q = headChild;
    while (q != c) { prev = q; q = q->next; }
    if (prev == NULL) headChild = c->next;
    else prev->next = c->next;
    delete c;
    return true;
}

// ---------------- Show (j - o) ----------------
void cetakParent(adrParent p) {
    cout << "  NIM: " << p->nim << " | " << p->nama << " | " << p->prodi
         << " | " << p->noHP << "\n";
}

void cetakChild(adrChild c) {
    cout << "  ID: " << c->idBarang << " | " << c->namaBarang << " | "
         << c->kategori << " | " << c->lokasi << " | " << c->tanggal
         << " | " << c->status << "\n";
}

void showAllParent() {                                               // j
    if (headParent == NULL) { cout << "  (kosong)\n"; return; }
    for (adrParent p = headParent; p != NULL; p = p->next) cetakParent(p);
}

void showAllChild() {                                                // k
    if (headChild == NULL) { cout << "  (kosong)\n"; return; }
    for (adrChild c = headChild; c != NULL; c = c->next) cetakChild(c);
}

void showChildDariParent(adrParent p) {                              // l
    if (p->firstRelasi == NULL) { cout << "  (tidak punya relasi)\n"; return; }
    for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next) {
        cout << "  [" << r->jenisLaporan << "]";
        cetakChild(r->child);
    }
}

void showAllParentDenganChild() {                                    // m
    if (headParent == NULL) { cout << "  (kosong)\n"; return; }
    for (adrParent p = headParent; p != NULL; p = p->next) {
        cetakParent(p);
        if (p->firstRelasi == NULL) cout << "      -> (belum ada laporan)\n";
        for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next)
            cout << "      -> [" << r->jenisLaporan << "] "
                 << r->child->idBarang << " - " << r->child->namaBarang << "\n";
    }
}

void showAllChildDenganParent() {                                    // n
    if (headChild == NULL) { cout << "  (kosong)\n"; return; }
    for (adrChild c = headChild; c != NULL; c = c->next) {
        cetakChild(c);
        bool ada = false;
        for (adrParent p = headParent; p != NULL; p = p->next) {
            adrRelasi r = findRelasi(p, c);
            if (r != NULL) {
                cout << "      -> [" << r->jenisLaporan << "] " << p->nim
                     << " - " << p->nama << "\n";
                ada = true;
            }
        }
        if (!ada) cout << "      -> (belum ada pelapor)\n";
    }
}

void showParentDariChild(adrChild c) {                               // o
    bool ada = false;
    for (adrParent p = headParent; p != NULL; p = p->next) {
        adrRelasi r = findRelasi(p, c);
        if (r != NULL) {
            cout << "  [" << r->jenisLaporan << "]";
            cetakParent(p);
            ada = true;
        }
    }
    if (!ada) cout << "  (tidak ada pelapor yang berelasi)\n";
}

// ---------------- Count (p, q, r) ----------------
int jumlahRelasi(adrParent p) {
    int n = 0;
    for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next) n++;
    return n;
}

void hitungRelasiParent() {                                          // p
    if (headParent == NULL) { cout << "  (kosong)\n"; return; }
    for (adrParent p = headParent; p != NULL; p = p->next)
        cout << "  " << p->nim << " | " << p->nama << " : "
             << jumlahRelasi(p) << " relasi\n";
}

int hitungRelasiChild(adrChild c) {                                  // q
    int n = 0;
    for (adrParent p = headParent; p != NULL; p = p->next)
        if (findRelasi(p, c) != NULL) n++;
    return n;
}

int hitungChildTanpaRelasi() {                                       // r
    int n = 0;
    for (adrChild c = headChild; c != NULL; c = c->next)
        if (hitungRelasiChild(c) == 0) n++;
    return n;
}

// ---------------- Edit (s) ----------------
// Mengganti child pada relasi milik parent p dari 'lama' menjadi 'baru'.
bool editRelasi(adrParent p, adrChild lama, adrChild baru) {
    if (p == NULL || lama == NULL || baru == NULL) return false;
    adrRelasi r = findRelasi(p, lama);
    if (r == NULL) return false;                         // relasi lama tidak ada
    if (findRelasi(p, baru) != NULL) return false;       // sudah berelasi ke baru
    r->child = baru;
    return true;
}

// ---------------- Validasi input ----------------
string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

bool statusValid(const string& st) {
    return st == "hilang" || st == "ditemukan" || st == "diklaim";
}

bool jenisValid(const string& jenis) {
    return jenis == "kehilangan" || jenis == "penemuan" || jenis == "klaim";
}

bool tanggalValid(const string& t) {                 // dd-mm-yyyy
    if (t.size() != 10 || t[2] != '-' || t[5] != '-') return false;
    for (int i = 0; i < 10; i++)
        if (i != 2 && i != 5 && !isdigit((unsigned char)t[i])) return false;
    int d = stoi(t.substr(0, 2)), m = stoi(t.substr(3, 2)),
        y = stoi(t.substr(6, 4));
    if (y < 1 || m < 1 || m > 12 || d < 1) return false;
    int hari[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool kabisat = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    int maks = hari[m - 1] + ((m == 2 && kabisat) ? 1 : 0);
    return d <= maks;
}

bool nimValid(long long nim) {                       // 12 digit
    return nim >= 100000000000LL && nim <= 999999999999LL;
}

// ---------------- Bersihkan memori ----------------
void hapusSemua() {
    while (headParent != NULL) {
        adrParent p = headParent;
        headParent = p->next;
        while (p->firstRelasi != NULL) {
            adrRelasi r = p->firstRelasi;
            p->firstRelasi = r->next;
            delete r;
        }
        delete p;
    }
    while (headChild != NULL) {
        adrChild c = headChild;
        headChild = c->next;
        delete c;
    }
}
