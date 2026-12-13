// ============================================================
//  lostfound.h
//  LOST & FOUND KAMPUS - Versi Final (100%)
//  Multi Linked List Tipe A (Parent - Relasi - Child, M ke N)
//
//  Dibuat oleh : Balqis, Jamil
//
//  Parent : Pelapor (mahasiswa)  -> NIM(long long, 12 digit), nama,
//                                   prodi, noHP
//  Child  : Barang               -> idBarang(int), namaBarang, kategori,
//                                   lokasi, tanggal, status
//  Relasi : Laporan              -> pointer ke Barang, jenisLaporan
//
//  Fitur (a - s, total nilai 100):
//    a. Insert parent   b. Insert child   c. Insert relation
//    d. Delete parent   e. Delete child   f. Delete relation
//    g. Find parent     h. Find child     i. Find relation
//    j. Show all parent k. Show all child
//    l. Show child dari parent tertentu
//    m. Show setiap parent beserta child-nya
//    n. Show setiap child beserta parent-nya
//    o. Show parent dari child tertentu
//    p. Count relasi setiap parent
//    q. Count relasi child tertentu
//    r. Count child tanpa relasi
//    s. Edit relasi (ganti child dari parent tertentu)
// ============================================================
#ifndef LOSTFOUND_H
#define LOSTFOUND_H

#include <string>

struct Barang;
struct Relasi;
struct Pelapor;
typedef Pelapor* adrParent;
typedef Barang*  adrChild;
typedef Relasi*  adrRelasi;

// ---------------- List Child ----------------
struct Barang {
    int idBarang;
    std::string namaBarang, kategori, lokasi, tanggal, status; // hilang/ditemukan/diklaim
    adrChild next;
};

// ---------------- List Relasi ----------------
struct Relasi {
    adrChild child;            // menunjuk ke elemen di list child
    std::string jenisLaporan;  // kehilangan / penemuan / klaim
    adrRelasi next;
};

// ---------------- List Parent ----------------
struct Pelapor {
    long long nim;             // NIM 12 digit (melebihi batas int)
    std::string nama, prodi, noHP;
    adrRelasi firstRelasi;     // list relasi milik parent ini
    adrParent next;
};

// ---------------- Akses awal list (dipakai tampilan web) ----------------
adrParent awalParent();
adrChild  awalChild();

// ---------------- Find (g, h, i) ----------------
adrParent findParent(long long nim);
adrChild  findChild(int id);
adrRelasi findRelasi(adrParent p, adrChild c);

// ---------------- Insert (a, b, c) ----------------
bool insertParent(long long nim, const std::string& nama,
                  const std::string& prodi, const std::string& hp);
bool insertChild(int id, const std::string& nama, const std::string& kat,
                 const std::string& lok, const std::string& tgl,
                 const std::string& st);
bool insertRelasi(adrParent p, adrChild c, const std::string& jenis);

// ---------------- Delete (d, e, f) ----------------
bool deleteParent(long long nim);                  // d (relasinya ikut dihapus)
bool deleteChild(int id);                          // e (relasi penunjuknya dihapus)
bool deleteRelasi(adrParent p, adrChild c);        // f

// ---------------- Show (j - o) ----------------
void cetakParent(adrParent p);
void cetakChild(adrChild c);
void showAllParent();                              // j
void showAllChild();                               // k
void showChildDariParent(adrParent p);             // l
void showAllParentDenganChild();                   // m
void showAllChildDenganParent();                   // n
void showParentDariChild(adrChild c);              // o

// ---------------- Count (p, q, r) ----------------
int  jumlahRelasi(adrParent p);                    // banyak relasi satu parent
void hitungRelasiParent();                         // p (semua parent)
int  hitungRelasiChild(adrChild c);                // q
int  hitungChildTanpaRelasi();                     // r

// ---------------- Edit (s) ----------------
bool editRelasi(adrParent p, adrChild lama, adrChild baru);

// ---------------- Validasi input ----------------
std::string toLower(std::string s);                // huruf kecil semua
bool statusValid(const std::string& st);           // hilang/ditemukan/diklaim
bool jenisValid(const std::string& jenis);         // kehilangan/penemuan/klaim
bool tanggalValid(const std::string& tgl);         // format dd-mm-yyyy
bool nimValid(long long nim);                      // tepat 12 digit

// ---------------- Bersihkan memori ----------------
void hapusSemua();

#endif
