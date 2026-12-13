// ============================================================
//  server.cpp
//  Tampilan web (localhost) - Lost & Found Kampus, Versi Final
//  Dibuat oleh : Balqis, Jamil
//
//  Semua logika Multi Linked List tetap di lostfound.h / lostfound.cpp
//  (sama persis dengan versi CLI). File ini hanya "jembatan":
//  menerima permintaan dari halaman web, memanggil fungsi MLL,
//  lalu mengirim hasilnya kembali. Server HTTP memakai library
//  httplib.h (cpp-httplib, MIT).
//
//  Kompilasi (Linux/Mac): g++ -std=c++17 server.cpp lostfound.cpp -o lostfound_web -pthread
//  Kompilasi (Windows)  : g++ -std=c++17 server.cpp lostfound.cpp -o lostfound_web.exe -lws2_32 -pthread
//  Jalankan dari folder ini, lalu buka http://localhost:8080
// ============================================================
#include <iostream>
#include <sstream>
#include <functional>
#include <map>
#include <mutex>
#include "httplib.h"
#include "lostfound.h"
using namespace std;
using httplib::Request;

// ---------------- Helper baca isian form ----------------
// Kesalahan input dilempar sebagai string, lalu ditangkap di main().
string teks(const Request& r, const string& kunci) {
    string s = r.get_param_value(kunci);
    if (s.empty()) throw string("Isian '" + kunci + "' tidak boleh kosong.");
    return s;
}

long long angka(const string& s) {
    size_t pos;
    long long v = stoll(s, &pos);
    if (pos != s.size()) throw invalid_argument("bukan angka");
    return v;
}

long long nimDari(const Request& r, const string& kunci) {
    try {
        long long v = angka(teks(r, kunci));
        if (nimValid(v)) return v;
    } catch (const exception&) {}
    throw string("NIM harus 12 digit angka.");
}

int idDari(const Request& r, const string& kunci) {
    try {
        long long v = angka(teks(r, kunci));
        if (v > 0 && v <= 2147483647LL) return (int)v;
    } catch (const exception&) {}
    throw string("ID barang harus bilangan bulat positif.");
}

adrParent pelaporDari(const Request& r, const string& kunci = "nim") {
    adrParent p = findParent(nimDari(r, kunci));
    if (!p) throw string("Pelapor tidak ditemukan.");
    return p;
}

adrChild barangDari(const Request& r, const string& kunci = "id") {
    adrChild c = findChild(idDari(r, kunci));
    if (!c) throw string("Barang tidak ditemukan.");
    return c;
}

// Fungsi MLL mencetak dengan cout; di sini hasil cetaknya ditangkap jadi teks.
string tangkap(function<void()> cetak) {
    ostringstream hasil;
    streambuf* asli = cout.rdbuf(hasil.rdbuf());
    cetak();
    cout.rdbuf(asli);
    return hasil.str();
}

// ---------------- Daftar aksi (a - s) ----------------
using Aksi = function<string(const Request&)>;

map<string, Aksi> aksi = {
    // --- Insert (a, b, c) ---
    {"tambah-pelapor", [](const Request& r) {
        if (!insertParent(nimDari(r, "nim"), teks(r, "nama"), teks(r, "prodi"), teks(r, "hp")))
            throw string("Gagal: NIM sudah ada.");
        return string("Pelapor ditambahkan.");
    }},
    {"tambah-barang", [](const Request& r) {
        string tgl = teks(r, "tanggal"), st = toLower(teks(r, "status"));
        if (!tanggalValid(tgl)) throw string("Tanggal tidak valid (format dd-mm-yyyy).");
        if (!statusValid(st)) throw string("Status harus hilang, ditemukan, atau diklaim.");
        if (!insertChild(idDari(r, "id"), teks(r, "nama"), teks(r, "kategori"), teks(r, "lokasi"), tgl, st))
            throw string("Gagal: ID sudah ada.");
        return string("Barang ditambahkan.");
    }},
    {"tambah-relasi", [](const Request& r) {
        adrParent p = pelaporDari(r);
        adrChild c = barangDari(r);
        string jenis = toLower(teks(r, "jenis"));
        if (!jenisValid(jenis)) throw string("Jenis harus kehilangan, penemuan, atau klaim.");
        if (!insertRelasi(p, c, jenis)) throw string("Gagal: relasi sudah ada.");
        return string("Relasi dibuat.");
    }},
    // --- Delete (d, e, f) ---
    {"hapus-pelapor", [](const Request& r) {
        if (!deleteParent(nimDari(r, "nim"))) throw string("Pelapor tidak ditemukan.");
        return string("Pelapor dan seluruh relasinya dihapus.");
    }},
    {"hapus-barang", [](const Request& r) {
        if (!deleteChild(idDari(r, "id"))) throw string("Barang tidak ditemukan.");
        return string("Barang dan relasi yang menunjuknya dihapus.");
    }},
    {"hapus-relasi", [](const Request& r) {
        adrParent p = pelaporDari(r);
        adrChild c = barangDari(r);
        if (!deleteRelasi(p, c)) throw string("Relasi tidak ada.");
        return string("Relasi dihapus.");
    }},
    // --- Find (g, h, i) ---
    {"cari-pelapor", [](const Request& r) {
        adrParent p = pelaporDari(r);
        return tangkap([&] { cetakParent(p); });
    }},
    {"cari-barang", [](const Request& r) {
        adrChild c = barangDari(r);
        return tangkap([&] { cetakChild(c); });
    }},
    {"cari-relasi", [](const Request& r) {
        adrParent p = pelaporDari(r);
        adrChild c = barangDari(r);
        adrRelasi rel = findRelasi(p, c);
        if (!rel) return string("Relasi TIDAK ada.");
        return "Relasi ADA, jenis: " + rel->jenisLaporan;
    }},
    // --- Show (j - o) ---
    {"tampil-semua-pelapor", [](const Request&) { return tangkap(showAllParent); }},
    {"tampil-semua-barang",  [](const Request&) { return tangkap(showAllChild); }},
    {"tampil-barang-pelapor", [](const Request& r) {
        adrParent p = pelaporDari(r);
        return tangkap([&] { showChildDariParent(p); });
    }},
    {"tampil-pelapor-dan-barang", [](const Request&) { return tangkap(showAllParentDenganChild); }},
    {"tampil-barang-dan-pelapor", [](const Request&) { return tangkap(showAllChildDenganParent); }},
    {"tampil-pelapor-barang", [](const Request& r) {
        adrChild c = barangDari(r);
        return tangkap([&] { showParentDariChild(c); });
    }},
    // --- Count (p, q, r) ---
    {"hitung-relasi-pelapor", [](const Request&) { return tangkap(hitungRelasiParent); }},
    {"hitung-relasi-barang", [](const Request& r) {
        adrChild c = barangDari(r);
        return "Barang " + to_string(c->idBarang) + " dimiliki " +
               to_string(hitungRelasiChild(c)) + " pelapor.";
    }},
    {"hitung-tanpa-relasi", [](const Request&) {
        return "Barang tanpa relasi: " + to_string(hitungChildTanpaRelasi());
    }},
    // --- Edit (s) ---
    {"edit-relasi", [](const Request& r) {
        adrParent p = pelaporDari(r);
        adrChild lama = barangDari(r, "idLama");
        if (!findRelasi(p, lama)) throw string("Pelapor tidak punya relasi ke barang lama.");
        adrChild baru = barangDari(r, "idBaru");
        if (!editRelasi(p, lama, baru)) throw string("Gagal: pelapor sudah berelasi dengan barang baru.");
        return string("Relasi berhasil diganti.");
    }},
};

// ---------------- JSON ----------------
string jsonStr(const string& s) {                 // teks -> "teks" (aman untuk JSON)
    string h = "\"";
    for (char c : s) {
        if (c == '"' || c == '\\') { h += '\\'; h += c; }
        else if (c == '\n') h += "\\n";                 // baris baru tetap dipertahankan
        else if ((unsigned char)c < 32) h += ' ';
        else h += c;
    }
    return h + "\"";
}

// Seluruh isi list parent (beserta relasinya) dan list child, untuk tabel di web.
string dataJson() {
    ostringstream j;
    const char* koma = "";
    j << "{\"pelapor\":[";
    for (adrParent p = awalParent(); p != NULL; p = p->next) {
        j << koma << "{\"nim\":" << p->nim << ",\"nama\":" << jsonStr(p->nama)
          << ",\"prodi\":" << jsonStr(p->prodi) << ",\"hp\":" << jsonStr(p->noHP) << ",\"relasi\":[";
        const char* k2 = "";
        for (adrRelasi r = p->firstRelasi; r != NULL; r = r->next) {
            j << k2 << "{\"id\":" << r->child->idBarang << ",\"nama\":" << jsonStr(r->child->namaBarang)
              << ",\"jenis\":" << jsonStr(r->jenisLaporan) << "}";
            k2 = ",";
        }
        j << "]}";
        koma = ",";
    }
    j << "],\"barang\":[";
    koma = "";
    for (adrChild c = awalChild(); c != NULL; c = c->next) {
        j << koma << "{\"id\":" << c->idBarang << ",\"nama\":" << jsonStr(c->namaBarang)
          << ",\"kategori\":" << jsonStr(c->kategori) << ",\"lokasi\":" << jsonStr(c->lokasi)
          << ",\"tanggal\":" << jsonStr(c->tanggal) << ",\"status\":" << jsonStr(c->status) << "}";
        koma = ",";
    }
    j << "]}";
    return j.str();
}

// ---------------- Server ----------------
int main() {
    httplib::Server svr;
    mutex kunci;                                   // satu permintaan diproses satu per satu

    if (!svr.set_mount_point("/", "./web")) {      // halaman web ada di folder web/
        cout << "Folder 'web' tidak ditemukan. Jalankan program dari folder final-100persen.\n";
        return 1;
    }

    svr.Get("/api/data", [&](const Request&, httplib::Response& res) {
        lock_guard<mutex> g(kunci);
        res.set_content(dataJson(), "application/json");
    });

    svr.Post("/api/(.+)", [&](const Request& req, httplib::Response& res) {
        lock_guard<mutex> g(kunci);
        auto it = aksi.find(req.matches[1]);
        bool ok = true;
        string pesan;
        if (it == aksi.end()) { ok = false; pesan = "Aksi tidak dikenal."; }
        else {
            try { pesan = it->second(req); }
            catch (const string& salah) { ok = false; pesan = salah; }
        }
        res.set_content(string("{\"ok\":") + (ok ? "true" : "false") + ",\"pesan\":" + jsonStr(pesan) + "}",
                        "application/json");
    });

    cout << "Server berjalan. Buka http://localhost:8080 di browser (Ctrl+C untuk berhenti)\n";
    svr.listen("127.0.0.1", 8080);
    hapusSemua();
    return 0;
}
