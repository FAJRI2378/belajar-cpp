#include <iostream>
#include <string>    // Mengelola tipe data teks (string) dan berbagai operasi manipulasi teks
#include <algorithm> // Menyediakan fungsi algoritma standar seperti transform
#include <cctype>    // Mengecek kategori karakter tunggal (huruf/angka) dan mengubah kapitalisasi huruf (::tolower)

using namespace std;

const int MAX_BUKU = 100;
const int MAX_ANGGOTA = 100;
const int MAX_TRANSAKSI = 200;

// ==================== STRUKTUR DATA (STRUCT) ====================
struct Buku {
    string idBuku;
    string judul;
    string penulis;
    string penerbit;
    int tahunTerbit;
    string kategori;
    int stokTotal;
    int stokTersedia;
    int totalDipinjam; // Menyimpan frekuensi peminjaman untuk statistik
};

struct Anggota {
    string idAnggota;
    string nama;
    string nimNip;
    string prodiUnit;
    string noTelp;
    bool statusAktif;
};

struct Transaksi {
    string idTransaksi;
    string idAnggota;
    string idBuku;
    string tanggalPinjam;   // Format: YYYY-MM-DD
    string tanggalKembali;  // Format: YYYY-MM-DD atau "-"
    string status;          // "Dipinjam" atau "Dikembalikan"
};

// ==================== FUNGSI BANTU (HELPER) ====================
string toLowerCase(string teks) {
    transform(teks.begin(), teks.end(), teks.begin(), ::tolower);
    return teks;
}

void garisPembatas(int panjang = 95) {
    cout << string(panjang, '=') << endl;
}

// Pengganti setw() & left dari <iomanip> menggunakan manipulasi <string>
string kolom(string teks, int lebar) {
    if ((int)teks.length() >= lebar) {
        return teks.substr(0, lebar - 1) + " ";
    }
    return teks + string(lebar - teks.length(), ' ');
}

int cariIndeksBukuById(Buku daftarBuku[], int jumlahBuku, string id) {
    for (int i = 0; i < jumlahBuku; i++) {
        if (toLowerCase(daftarBuku[i].idBuku) == toLowerCase(id)) {
            return i;
        }
    }
    return -1;
}

int cariIndeksAnggotaById(Anggota daftarAnggota[], int jumlahAnggota, string id) {
    for (int i = 0; i < jumlahAnggota; i++) {
        if (toLowerCase(daftarAnggota[i].idAnggota) == toLowerCase(id)) {
            return i;
        }
    }
    return -1;
}

int cariIndeksTransaksiById(Transaksi daftarTransaksi[], int jumlahTransaksi, string id) {
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (toLowerCase(daftarTransaksi[i].idTransaksi) == toLowerCase(id)) {
            return i;
        }
    }
    return -1;
}

// ==================== INISIALISASI DATA AWAL ====================
void inisialisasiDataDummy(Buku daftarBuku[], int &jumlahBuku,
                           Anggota daftarAnggota[], int &jumlahAnggota,
                           Transaksi daftarTransaksi[], int &jumlahTransaksi) {
    // Data Awal Buku
    daftarBuku[0] = {"B001", "Algoritma dan Pemrograman C++", "Rinaldi Munir", "Informatika", 2022, "Teknologi", 5, 4, 12};
    daftarBuku[1] = {"B002", "Struktur Data Modern", "Rosa A.S.", "Modula", 2023, "Teknologi", 4, 3, 9};
    daftarBuku[2] = {"B003", "Bumi Manusia", "Pramoedya Ananta Toer", "Lentera Dipantara", 2005, "Sastra", 3, 3, 15};
    daftarBuku[3] = {"B004", "Fisika Dasar Jilid 1", "Halliday Resnick", "Erlangga", 2020, "Sains", 6, 6, 5};
    daftarBuku[4] = {"B005", "Sejarah Nusantara", "M.C. Ricklefs", "Serambi", 2019, "Sejarah", 2, 2, 4};
    jumlahBuku = 5;

    // Data Awal Anggota
    daftarAnggota[0] = {"A001", "Andi Pratama", "2401001", "Teknik Informatika", "081234567890", true};
    daftarAnggota[1] = {"A002", "Siti Rahmawati", "2401002", "Sistem Informasi", "081298765432", true};
    daftarAnggota[2] = {"A003", "Budi Santoso", "19850101", "Dosen Teknik", "081355566677", true};
    jumlahAnggota = 3;

    // Data Awal Transaksi
    daftarTransaksi[0] = {"T001", "A001", "B001", "2026-11-25", "-", "Dipinjam"};
    daftarTransaksi[1] = {"T002", "A002", "B002", "2026-12-01", "-", "Dipinjam"};
    daftarTransaksi[2] = {"T003", "A003", "B003", "2026-11-10", "2026-11-17", "Dikembalikan"};
    jumlahTransaksi = 3;
}

// ==================== FITUR 1A: CRUD DATA BUKU ====================
void tampilkanSemuaBuku(Buku daftarBuku[], int jumlahBuku) {
    garisPembatas(112);
    cout << kolom("ID", 7)
         << kolom("Judul Buku", 32)
         << kolom("Penulis", 22)
         << kolom("Penerbit", 16)
         << kolom("Tahun", 7)
         << kolom("Kategori", 13)
         << kolom("Stok (Ada/Tot)", 15) << endl;
    garisPembatas(112);

    if (jumlahBuku == 0) {
        cout << "Belum ada data buku tersimpan.\n";
    } else {
        for (int i = 0; i < jumlahBuku; i++) {
            string infoStok = to_string(daftarBuku[i].stokTersedia) + "/" + to_string(daftarBuku[i].stokTotal);
            cout << kolom(daftarBuku[i].idBuku, 7)
                 << kolom(daftarBuku[i].judul, 32)
                 << kolom(daftarBuku[i].penulis, 22)
                 << kolom(daftarBuku[i].penerbit, 16)
                 << kolom(to_string(daftarBuku[i].tahunTerbit), 7)
                 << kolom(daftarBuku[i].kategori, 13)
                 << kolom(infoStok, 15) << endl;
        }
    }
    garisPembatas(112);
}

void tambahBuku(Buku daftarBuku[], int &jumlahBuku) {
    if (jumlahBuku >= MAX_BUKU) {
        cout << "[!] Kapasitas penyimpanan buku penuh!\n";
        return;
    }

    Buku baru;
    cout << "\n--- Tambah Data Buku Baru ---\n";
    cout << "ID Buku (misal B006) : ";
    getline(cin >> ws, baru.idBuku);

    if (cariIndeksBukuById(daftarBuku, jumlahBuku, baru.idBuku) != -1) {
        cout << "[!] ID Buku sudah terdaftar!\n";
        return;
    }

    cout << "Judul Buku           : "; getline(cin >> ws, baru.judul);
    cout << "Penulis              : "; getline(cin >> ws, baru.penulis);
    cout << "Penerbit             : "; getline(cin >> ws, baru.penerbit);
    cout << "Tahun Terbit         : "; cin >> baru.tahunTerbit;
    cout << "Kategori             : "; getline(cin >> ws, baru.kategori);
    cout << "Jumlah Eksemplar     : "; cin >> baru.stokTotal;

    if (baru.stokTotal < 0) baru.stokTotal = 0;
    baru.stokTersedia = baru.stokTotal;
    baru.totalDipinjam = 0;

    daftarBuku[jumlahBuku] = baru;
    jumlahBuku++;
    cout << "[OK] Data buku berhasil ditambahkan!\n";
}

void ubahBuku(Buku daftarBuku[], int jumlahBuku) {
    string id;
    cout << "\nMasukkan ID Buku yang akan diubah: ";
    getline(cin >> ws, id);

    int idx = cariIndeksBukuById(daftarBuku, jumlahBuku, id);
    if (idx == -1) {
        cout << "[!] Buku dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    int sedangDipinjam = daftarBuku[idx].stokTotal - daftarBuku[idx].stokTersedia;
    cout << "Data ditemukan: " << daftarBuku[idx].judul << endl;
    cout << "Judul Baru           : "; getline(cin >> ws, daftarBuku[idx].judul);
    cout << "Penulis Baru         : "; getline(cin >> ws, daftarBuku[idx].penulis);
    cout << "Penerbit Baru        : "; getline(cin >> ws, daftarBuku[idx].penerbit);
    cout << "Tahun Terbit Baru    : "; cin >> daftarBuku[idx].tahunTerbit;
    cout << "Kategori Baru        : "; getline(cin >> ws, daftarBuku[idx].kategori);

    int totalBaru;
    cout << "Total Eksemplar Baru (minimal " << sedangDipinjam << " karena sedang dipinjam): ";
    cin >> totalBaru;

    if (totalBaru < sedangDipinjam) {
        cout << "[!] Jumlah total tidak boleh kurang dari buku yang sedang dipinjam (" << sedangDipinjam << "). Stok tidak diubah.\n";
    } else {
        daftarBuku[idx].stokTotal = totalBaru;
        daftarBuku[idx].stokTersedia = totalBaru - sedangDipinjam;
    }
    cout << "[OK] Data buku berhasil diperbarui!\n";
}

void hapusBuku(Buku daftarBuku[], int &jumlahBuku) {
    string id;
    cout << "\nMasukkan ID Buku yang akan dihapus: ";
    getline(cin >> ws, id);

    int idx = cariIndeksBukuById(daftarBuku, jumlahBuku, id);
    if (idx == -1) {
        cout << "[!] Buku dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    if (daftarBuku[idx].stokTersedia < daftarBuku[idx].stokTotal) {
        cout << "[!] Buku tidak dapat dihapus karena masih ada eksemplar yang sedang dipinjam!\n";
        return;
    }

    for (int i = idx; i < jumlahBuku - 1; i++) {
        daftarBuku[i] = daftarBuku[i + 1];
    }
    jumlahBuku--;
    cout << "[OK] Data buku berhasil dihapus!\n";
}

void menuKelolaBuku(Buku daftarBuku[], int &jumlahBuku) {
    int pilihan;
    do {
        cout << "\n=== KELOLA DATA BUKU ===\n";
        cout << "1. Tampilkan Semua Buku\n";
        cout << "2. Tambah Buku\n";
        cout << "3. Ubah Data Buku\n";
        cout << "4. Hapus Buku\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: tampilkanSemuaBuku(daftarBuku, jumlahBuku); break;
            case 2: tambahBuku(daftarBuku, jumlahBuku); break;
            case 3: ubahBuku(daftarBuku, jumlahBuku); break;
            case 4: hapusBuku(daftarBuku, jumlahBuku); break;
            case 0: break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// ==================== FITUR 1B: CRUD DATA ANGGOTA ====================
void tampilkanSemuaAnggota(Anggota daftarAnggota[], int jumlahAnggota) {
    garisPembatas(95);
    cout << kolom("ID", 8)
         << kolom("Nama Lengkap", 24)
         << kolom("NIM/NIP", 15)
         << kolom("Prodi / Unit", 22)
         << kolom("No. Telepon", 15)
         << kolom("Status", 10) << endl;
    garisPembatas(95);

    if (jumlahAnggota == 0) {
        cout << "Belum ada data anggota tersimpan.\n";
    } else {
        for (int i = 0; i < jumlahAnggota; i++) {
            cout << kolom(daftarAnggota[i].idAnggota, 8)
                 << kolom(daftarAnggota[i].nama, 24)
                 << kolom(daftarAnggota[i].nimNip, 15)
                 << kolom(daftarAnggota[i].prodiUnit, 22)
                 << kolom(daftarAnggota[i].noTelp, 15)
                 << kolom(daftarAnggota[i].statusAktif ? "Aktif" : "Nonaktif", 10) << endl;
        }
    }
    garisPembatas(95);
}

void tambahAnggota(Anggota daftarAnggota[], int &jumlahAnggota) {
    if (jumlahAnggota >= MAX_ANGGOTA) {
        cout << "[!] Kapasitas data anggota penuh!\n";
        return;
    }

    Anggota baru;
    cout << "\n--- Tambah Data Anggota Baru ---\n";
    cout << "ID Anggota (misal A004) : ";
    getline(cin >> ws, baru.idAnggota);

    if (cariIndeksAnggotaById(daftarAnggota, jumlahAnggota, baru.idAnggota) != -1) {
        cout << "[!] ID Anggota sudah terdaftar!\n";
        return;
    }

    cout << "Nama Lengkap            : "; getline(cin >> ws, baru.nama);
    cout << "NIM / NIP               : "; getline(cin >> ws, baru.nimNip);
    cout << "Program Studi / Unit    : "; getline(cin >> ws, baru.prodiUnit);
    cout << "No. Telepon             : "; getline(cin >> ws, baru.noTelp);
    baru.statusAktif = true;

    daftarAnggota[jumlahAnggota] = baru;
    jumlahAnggota++;
    cout << "[OK] Data anggota berhasil ditambahkan!\n";
}

void ubahAnggota(Anggota daftarAnggota[], int jumlahAnggota) {
    string id;
    cout << "\nMasukkan ID Anggota yang akan diubah: ";
    getline(cin >> ws, id);

    int idx = cariIndeksAnggotaById(daftarAnggota, jumlahAnggota, id);
    if (idx == -1) {
        cout << "[!] Anggota dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    int statusInput;
    cout << "Data ditemukan: " << daftarAnggota[idx].nama << endl;
    cout << "Nama Baru            : "; getline(cin >> ws, daftarAnggota[idx].nama);
    cout << "NIM/NIP Baru         : "; getline(cin >> ws, daftarAnggota[idx].nimNip);
    cout << "Prodi/Unit Baru      : "; getline(cin >> ws, daftarAnggota[idx].prodiUnit);
    cout << "No. Telepon Baru     : "; getline(cin >> ws, daftarAnggota[idx].noTelp);
    cout << "Status (1=Aktif, 0=Nonaktif): "; cin >> statusInput;
    daftarAnggota[idx].statusAktif = (statusInput == 1);

    cout << "[OK] Data anggota berhasil diperbarui!\n";
}

void hapusAnggota(Anggota daftarAnggota[], int &jumlahAnggota,
                  Transaksi daftarTransaksi[], int jumlahTransaksi) {
    string id;
    cout << "\nMasukkan ID Anggota yang akan dihapus: ";
    getline(cin >> ws, id);

    int idx = cariIndeksAnggotaById(daftarAnggota, jumlahAnggota, id);
    if (idx == -1) {
        cout << "[!] Anggota dengan ID " << id << " tidak ditemukan.\n";
        return;
    }

    // Cek apakah anggota masih meminjam buku
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (toLowerCase(daftarTransaksi[i].idAnggota) == toLowerCase(id) &&
            daftarTransaksi[i].status == "Dipinjam") {
            cout << "[!] Anggota tidak dapat dihapus karena masih memiliki pinjaman aktif!\n";
            return;
        }
    }

    for (int i = idx; i < jumlahAnggota - 1; i++) {
        daftarAnggota[i] = daftarAnggota[i + 1];
    }
    jumlahAnggota--;
    cout << "[OK] Data anggota berhasil dihapus!\n";
}

void menuKelolaAnggota(Anggota daftarAnggota[], int &jumlahAnggota,
                       Transaksi daftarTransaksi[], int jumlahTransaksi) {
    int pilihan;
    do {
        cout << "\n=== KELOLA DATA ANGGOTA ===\n";
        cout << "1. Tampilkan Semua Anggota\n";
        cout << "2. Tambah Anggota\n";
        cout << "3. Ubah Data Anggota\n";
        cout << "4. Hapus Anggota\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: tampilkanSemuaAnggota(daftarAnggota, jumlahAnggota); break;
            case 2: tambahAnggota(daftarAnggota, jumlahAnggota); break;
            case 3: ubahAnggota(daftarAnggota, jumlahAnggota); break;
            case 4: hapusAnggota(daftarAnggota, jumlahAnggota, daftarTransaksi, jumlahTransaksi); break;
            case 0: break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// ==================== FITUR 4: TRANSAKSI & LAPORAN PERIODE ====================
void pinjamBuku(Buku daftarBuku[], int jumlahBuku,
                Anggota daftarAnggota[], int jumlahAnggota,
                Transaksi daftarTransaksi[], int &jumlahTransaksi) {
    if (jumlahTransaksi >= MAX_TRANSAKSI) {
        cout << "[!] Kapasitas log transaksi penuh!\n";
        return;
    }

    string idAnggota, idBuku, tglPinjam;
    cout << "\n--- Transaksi Peminjaman Buku ---\n";
    cout << "Masukkan ID Anggota : "; getline(cin >> ws, idAnggota);

    int idxAnggota = cariIndeksAnggotaById(daftarAnggota, jumlahAnggota, idAnggota);
    if (idxAnggota == -1) {
        cout << "[!] ID Anggota tidak ditemukan.\n";
        return;
    }
    if (!daftarAnggota[idxAnggota].statusAktif) {
        cout << "[!] Status anggota tidak aktif. Peminjaman ditolak.\n";
        return;
    }

    cout << "Masukkan ID Buku    : "; getline(cin >> ws, idBuku);
    int idxBuku = cariIndeksBukuById(daftarBuku, jumlahBuku, idBuku);
    if (idxBuku == -1) {
        cout << "[!] ID Buku tidak ditemukan.\n";
        return;
    }
    if (daftarBuku[idxBuku].stokTersedia <= 0) {
        cout << "[!] Maaf, stok buku \"" << daftarBuku[idxBuku].judul << "\" sedang habis.\n";
        return;
    }

    cout << "Tanggal Pinjam (YYYY-MM-DD) : "; getline(cin >> ws, tglPinjam);

    // Generate ID Transaksi otomatis
    string idTrx = "T" + string(3 - to_string(jumlahTransaksi + 1).length(), '0') + to_string(jumlahTransaksi + 1);

    Transaksi trxBaru = {
        idTrx,
        daftarAnggota[idxAnggota].idAnggota,
        daftarBuku[idxBuku].idBuku,
        tglPinjam,
        "-",
        "Dipinjam"
    };

    daftarTransaksi[jumlahTransaksi] = trxBaru;
    jumlahTransaksi++;

    // Update stok dan statistik buku
    daftarBuku[idxBuku].stokTersedia--;
    daftarBuku[idxBuku].totalDipinjam++;

    cout << "[OK] Peminjaman berhasil dicatat! ID Transaksi: " << idTrx << endl;
}

void kembalikanBuku(Buku daftarBuku[], int jumlahBuku,
                    Transaksi daftarTransaksi[], int jumlahTransaksi) {
    string idTrx, tglKembali;
    cout << "\n--- Transaksi Pengembalian Buku ---\n";
    cout << "Masukkan ID Transaksi : "; getline(cin >> ws, idTrx);

    int idxTrx = cariIndeksTransaksiById(daftarTransaksi, jumlahTransaksi, idTrx);
    if (idxTrx == -1) {
        cout << "[!] ID Transaksi tidak ditemukan.\n";
        return;
    }
    if (daftarTransaksi[idxTrx].status == "Dikembalikan") {
        cout << "[!] Transaksi ini sudah dikembalikan sebelumnya pada tanggal "
             << daftarTransaksi[idxTrx].tanggalKembali << ".\n";
        return;
    }

    cout << "Tanggal Kembali (YYYY-MM-DD) : "; getline(cin >> ws, tglKembali);

    daftarTransaksi[idxTrx].tanggalKembali = tglKembali;
    daftarTransaksi[idxTrx].status = "Dikembalikan";

    int idxBuku = cariIndeksBukuById(daftarBuku, jumlahBuku, daftarTransaksi[idxTrx].idBuku);
    if (idxBuku != -1) {
        daftarBuku[idxBuku].stokTersedia++;
    }

    cout << "[OK] Pengembalian buku berhasil diproses!\n";
}

void tampilkanRiwayatTransaksi(Transaksi daftarTransaksi[], int jumlahTransaksi,
                               Buku daftarBuku[], int jumlahBuku,
                               Anggota daftarAnggota[], int jumlahAnggota) {
    garisPembatas(105);
    cout << kolom("ID Trx", 8)
         << kolom("Peminjam", 20)
         << kolom("Judul Buku", 28)
         << kolom("Tgl Pinjam", 14)
         << kolom("Tgl Kembali", 14)
         << kolom("Status", 15) << endl;
    garisPembatas(105);

    if (jumlahTransaksi == 0) {
        cout << "Belum ada riwayat transaksi.\n";
    } else {
        for (int i = 0; i < jumlahTransaksi; i++) {
            int idxA = cariIndeksAnggotaById(daftarAnggota, jumlahAnggota, daftarTransaksi[i].idAnggota);
            int idxB = cariIndeksBukuById(daftarBuku, jumlahBuku, daftarTransaksi[i].idBuku);

            string namaPeminjam = (idxA != -1) ? daftarAnggota[idxA].nama : daftarTransaksi[i].idAnggota;
            string judulBuku = (idxB != -1) ? daftarBuku[idxB].judul : daftarTransaksi[i].idBuku;

            cout << kolom(daftarTransaksi[i].idTransaksi, 8)
                 << kolom(namaPeminjam, 20)
                 << kolom(judulBuku, 28)
                 << kolom(daftarTransaksi[i].tanggalPinjam, 14)
                 << kolom(daftarTransaksi[i].tanggalKembali, 14)
                 << kolom(daftarTransaksi[i].status, 15) << endl;
        }
    }
    garisPembatas(105);
}

void laporanAktivitasPeriode(Transaksi daftarTransaksi[], int jumlahTransaksi,
                             Buku daftarBuku[], int jumlahBuku,
                             Anggota daftarAnggota[], int jumlahAnggota) {
    string tglAwal, tglAkhir;
    cout << "\n--- Laporan Aktivitas Berdasarkan Periode ---\n";
    cout << "Tanggal Awal  (YYYY-MM-DD) : "; getline(cin >> ws, tglAwal);
    cout << "Tanggal Akhir (YYYY-MM-DD) : "; getline(cin >> ws, tglAkhir);

    int totalPinjamPeriode = 0;
    int totalKembaliPeriode = 0;

    garisPembatas(105);
    cout << "AKTIVITAS PERPUSTAKAAN PERIODE " << tglAwal << " s/d " << tglAkhir << endl;
    garisPembatas(105);
    cout << kolom("ID Trx", 8)
         << kolom("Peminjam", 20)
         << kolom("Judul Buku", 28)
         << kolom("Tgl Pinjam", 14)
         << kolom("Tgl Kembali", 14)
         << kolom("Status", 15) << endl;
    garisPembatas(105);

    for (int i = 0; i < jumlahTransaksi; i++) {
        bool masukPinjam = (daftarTransaksi[i].tanggalPinjam >= tglAwal &&
                            daftarTransaksi[i].tanggalPinjam <= tglAkhir);
        bool masukKembali = (daftarTransaksi[i].tanggalKembali != "-" &&
                             daftarTransaksi[i].tanggalKembali >= tglAwal &&
                             daftarTransaksi[i].tanggalKembali <= tglAkhir);

        if (masukPinjam || masukKembali) {
            if (masukPinjam) totalPinjamPeriode++;
            if (masukKembali) totalKembaliPeriode++;

            int idxA = cariIndeksAnggotaById(daftarAnggota, jumlahAnggota, daftarTransaksi[i].idAnggota);
            int idxB = cariIndeksBukuById(daftarBuku, jumlahBuku, daftarTransaksi[i].idBuku);
            string namaPeminjam = (idxA != -1) ? daftarAnggota[idxA].nama : daftarTransaksi[i].idAnggota;
            string judulBuku = (idxB != -1) ? daftarBuku[idxB].judul : daftarTransaksi[i].idBuku;

            cout << kolom(daftarTransaksi[i].idTransaksi, 8)
                 << kolom(namaPeminjam, 20)
                 << kolom(judulBuku, 28)
                 << kolom(daftarTransaksi[i].tanggalPinjam, 14)
                 << kolom(daftarTransaksi[i].tanggalKembali, 14)
                 << kolom(daftarTransaksi[i].status, 15) << endl;
        }
    }
    garisPembatas(105);
    cout << "Ringkasan Periode Ini:\n";
    cout << "- Total Peminjaman Baru : " << totalPinjamPeriode << " transaksi\n";
    cout << "- Total Pengembalian    : " << totalKembaliPeriode << " transaksi\n";
}

void menuTransaksi(Buku daftarBuku[], int jumlahBuku,
                   Anggota daftarAnggota[], int jumlahAnggota,
                   Transaksi daftarTransaksi[], int &jumlahTransaksi) {
    int pilihan;
    do {
        cout << "\n=== TRANSAKSI PEMINJAMAN & PENGEMBALIAN ===\n";
        cout << "1. Pinjam Buku\n";
        cout << "2. Kembalikan Buku\n";
        cout << "3. Tampilkan Semua Riwayat Transaksi\n";
        cout << "4. Laporan Aktivitas Berdasarkan Periode\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: pinjamBuku(daftarBuku, jumlahBuku, daftarAnggota, jumlahAnggota, daftarTransaksi, jumlahTransaksi); break;
            case 2: kembalikanBuku(daftarBuku, jumlahBuku, daftarTransaksi, jumlahTransaksi); break;
            case 3: tampilkanRiwayatTransaksi(daftarTransaksi, jumlahTransaksi, daftarBuku, jumlahBuku, daftarAnggota, jumlahAnggota); break;
            case 4: laporanAktivitasPeriode(daftarTransaksi, jumlahTransaksi, daftarBuku, jumlahBuku, daftarAnggota, jumlahAnggota); break;
            case 0: break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// ==================== FITUR 3: PENCARIAN & PENGURUTAN BUKU ====================
void cariBuku(Buku daftarBuku[], int jumlahBuku) {
    int kriteria;
    cout << "\n--- Pencarian Buku ---\n";
    cout << "Cari berdasarkan:\n";
    cout << "1. Judul Buku\n";
    cout << "2. Nama Penulis\n";
    cout << "3. Kategori\n";
    cout << "4. Tahun Terbit\n";
    cout << "Pilihan: ";
    cin >> kriteria;

    Buku hasil[MAX_BUKU];
    int jumlahHasil = 0;

    if (kriteria >= 1 && kriteria <= 3) {
        string kataKunci;
        cout << "Masukkan kata kunci: ";
        getline(cin >> ws, kataKunci);
        string keyLower = toLowerCase(kataKunci);

        for (int i = 0; i < jumlahBuku; i++) {
            string target;
            if (kriteria == 1) target = toLowerCase(daftarBuku[i].judul);
            else if (kriteria == 2) target = toLowerCase(daftarBuku[i].penulis);
            else target = toLowerCase(daftarBuku[i].kategori);

            if (target.find(keyLower) != string::npos) {
                hasil[jumlahHasil++] = daftarBuku[i];
            }
        }
    } else if (kriteria == 4) {
        int tahun;
        cout << "Masukkan Tahun Terbit: ";
        cin >> tahun;

        for (int i = 0; i < jumlahBuku; i++) {
            if (daftarBuku[i].tahunTerbit == tahun) {
                hasil[jumlahHasil++] = daftarBuku[i];
            }
        }
    } else {
        cout << "[!] Kriteria tidak valid.\n";
        return;
    }

    cout << "\nDitemukan " << jumlahHasil << " buku yang sesuai:\n";
    tampilkanSemuaBuku(hasil, jumlahHasil);
}

void urutkanBuku(Buku daftarBuku[], int jumlahBuku) {
    int kriteria;
    cout << "\n--- Pengurutan Data Buku ---\n";
    cout << "Urutkan berdasarkan:\n";
    cout << "1. Judul Buku (A - Z)\n";
    cout << "2. Nama Penulis (A - Z)\n";
    cout << "3. Kategori (A - Z)\n";
    cout << "4. Tahun Terbit (Terbaru ke Terlama)\n";
    cout << "Pilihan: ";
    cin >> kriteria;

    if (kriteria < 1 || kriteria > 4) {
        cout << "[!] Pilihan tidak valid.\n";
        return;
    }

    // Bubble Sort
    for (int i = 0; i < jumlahBuku - 1; i++) {
        for (int j = 0; j < jumlahBuku - i - 1; j++) {
            bool tukar = false;
            if (kriteria == 1 && toLowerCase(daftarBuku[j].judul) > toLowerCase(daftarBuku[j + 1].judul)) {
                tukar = true;
            } else if (kriteria == 2 && toLowerCase(daftarBuku[j].penulis) > toLowerCase(daftarBuku[j + 1].penulis)) {
                tukar = true;
            } else if (kriteria == 3 && toLowerCase(daftarBuku[j].kategori) > toLowerCase(daftarBuku[j + 1].kategori)) {
                tukar = true;
            } else if (kriteria == 4 && daftarBuku[j].tahunTerbit < daftarBuku[j + 1].tahunTerbit) {
                tukar = true;
            }

            if (tukar) {
                Buku temp = daftarBuku[j];
                daftarBuku[j] = daftarBuku[j + 1];
                daftarBuku[j + 1] = temp;
            }
        }
    }

    cout << "[OK] Data buku berhasil diurutkan:\n";
    tampilkanSemuaBuku(daftarBuku, jumlahBuku);
}

void menuCariDanUrut(Buku daftarBuku[], int jumlahBuku) {
    int pilihan;
    do {
        cout << "\n=== PENCARIAN & PENGURUTAN DATA BUKU ===\n";
        cout << "1. Cari Buku\n";
        cout << "2. Urutkan Daftar Buku\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: cariBuku(daftarBuku, jumlahBuku); break;
            case 2: urutkanBuku(daftarBuku, jumlahBuku); break;
            case 0: break;
            default: cout << "[!] Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);
}

// ==================== FITUR 2: STATISTIK & ANALISIS DATA ====================
void tampilkanStatistik(Buku daftarBuku[], int jumlahBuku,
                        Anggota daftarAnggota[], int jumlahAnggota,
                        Transaksi daftarTransaksi[], int jumlahTransaksi) {
    garisPembatas(75);
    cout << "               STATISTIK & ANALISIS DIGITAL LIBRARY SYSTEM\n";
    garisPembatas(75);

    int totalEksemplar = 0;
    int totalTersedia = 0;
    int idxTerpopuler = 0;

    for (int i = 0; i < jumlahBuku; i++) {
        totalEksemplar += daftarBuku[i].stokTotal;
        totalTersedia += daftarBuku[i].stokTersedia;
        if (daftarBuku[i].totalDipinjam > daftarBuku[idxTerpopuler].totalDipinjam) {
            idxTerpopuler = i;
        }
    }
    int totalDipinjamSaatIni = totalEksemplar - totalTersedia;

    // 1. Ringkasan Ketersediaan Koleksi
    cout << "1. RINGKASAN KOLEKSI BUKU\n";
    cout << "   - Total Judul Buku          : " << jumlahBuku << " judul\n";
    cout << "   - Total Seluruh Eksemplar   : " << totalEksemplar << " eksemplar\n";
    cout << "   - Eksemplar Tersedia di Rak : " << totalTersedia << " eksemplar\n";
    cout << "   - Eksemplar Sedang Dipinjam : " << totalDipinjamSaatIni << " eksemplar\n\n";

    // 2. Jumlah Koleksi Berdasarkan Kategori
    cout << "2. JUMLAH KOLEKSI BERDASARKAN KATEGORI\n";
    string daftarKategori[MAX_BUKU];
    int jumlahJudulKategori[MAX_BUKU] = {0};
    int jumlahEksKategori[MAX_BUKU] = {0};
    int totalKategoriUnik = 0;

    for (int i = 0; i < jumlahBuku; i++) {
        int posisi = -1;
        for (int k = 0; k < totalKategoriUnik; k++) {
            if (toLowerCase(daftarKategori[k]) == toLowerCase(daftarBuku[i].kategori)) {
                posisi = k;
                break;
            }
        }
        if (posisi == -1) {
            daftarKategori[totalKategoriUnik] = daftarBuku[i].kategori;
            jumlahJudulKategori[totalKategoriUnik] = 1;
            jumlahEksKategori[totalKategoriUnik] = daftarBuku[i].stokTotal;
            totalKategoriUnik++;
        } else {
            jumlahJudulKategori[posisi]++;
            jumlahEksKategori[posisi] += daftarBuku[i].stokTotal;
        }
    }

    for (int k = 0; k < totalKategoriUnik; k++) {
        cout << "   - " << kolom(daftarKategori[k], 15)
             << ": " << jumlahJudulKategori[k] << " judul ("
             << jumlahEksKategori[k] << " eksemplar)\n";
    }
    cout << endl;

    // 3. Informasi Buku Paling Banyak Dipinjam
    cout << "3. BUKU PALING BANYAK DIPINJAM\n";
    if (jumlahBuku > 0) {
        cout << "   - Judul Buku   : " << daftarBuku[idxTerpopuler].judul
             << " (" << daftarBuku[idxTerpopuler].idBuku << ")\n";
        cout << "   - Penulis      : " << daftarBuku[idxTerpopuler].penulis << "\n";
        cout << "   - Frekuensi    : Dipinjam sebanyak "
             << daftarBuku[idxTerpopuler].totalDipinjam << " kali\n\n";
    } else {
        cout << "   - Belum ada data buku.\n\n";
    }

    // 4. Ringkasan Anggota & Transaksi
    int anggotaAktif = 0;
    for (int i = 0; i < jumlahAnggota; i++) {
        if (daftarAnggota[i].statusAktif) anggotaAktif++;
    }
    cout << "4. AKTIVITAS ANGGOTA & TRANSAKSI\n";
    cout << "   - Total Anggota Terdaftar   : " << jumlahAnggota << " orang (" << anggotaAktif << " aktif)\n";
    cout << "   - Total Riwayat Transaksi   : " << jumlahTransaksi << " transaksi\n";
    garisPembatas(75);
}

// ==================== PROGRAM UTAMA (MAIN) ====================
int main() {
    Buku daftarBuku[MAX_BUKU];
    Anggota daftarAnggota[MAX_ANGGOTA];
    Transaksi daftarTransaksi[MAX_TRANSAKSI];

    int jumlahBuku = 0;
    int jumlahAnggota = 0;
    int jumlahTransaksi = 0;

    // Muat data awal agar siap diuji
    inisialisasiDataDummy(daftarBuku, jumlahBuku, daftarAnggota, jumlahAnggota, daftarTransaksi, jumlahTransaksi);

    int pilihanUtama;
    do {
        cout << "\n=============================================\n";
        cout << "        DIGITAL LIBRARY SYSTEM (DLS)         \n";
        cout << "=============================================\n";
        cout << "1. Kelola Data Buku (Tambah/Tampil/Ubah/Hapus)\n";
        cout << "2. Kelola Data Anggota (Tambah/Tampil/Ubah/Hapus)\n";
        cout << "3. Transaksi Peminjaman & Pengembalian\n";
        cout << "4. Pencarian & Pengurutan Data Buku\n";
        cout << "5. Statistik & Analisis Perpustakaan\n";
        cout << "0. Keluar Aplikasi\n";
        cout << "---------------------------------------------\n";
        cout << "Masukkan pilihan Anda: ";
        cin >> pilihanUtama;

        switch (pilihanUtama) {
            case 1:
                menuKelolaBuku(daftarBuku, jumlahBuku);
                break;
            case 2:
                menuKelolaAnggota(daftarAnggota, jumlahAnggota, daftarTransaksi, jumlahTransaksi);
                break;
            case 3:
                menuTransaksi(daftarBuku, jumlahBuku, daftarAnggota, jumlahAnggota, daftarTransaksi, jumlahTransaksi);
                break;
            case 4:
                menuCariDanUrut(daftarBuku, jumlahBuku);
                break;
            case 5:
                tampilkanStatistik(daftarBuku, jumlahBuku, daftarAnggota, jumlahAnggota, daftarTransaksi, jumlahTransaksi);
                break;
            case 0:
                cout << "\nTerima kasih telah menggunakan Digital Library System.\n";
                break;
            default:
                cout << "[!] Pilihan menu tidak tersedia. Silakan coba lagi.\n";
        }
    } while (pilihanUtama != 0);

    return 0;
}


 /** 
 start/ bulet terminator (memulai)
 arrow / panah mengarakan
   buat if preparation inisialisasi/ pemberian nilai awal
     ___
   /____/  data / membaca input dan menampilkan output
    _____
   |_____| process = proses pengerjaan
   
*/