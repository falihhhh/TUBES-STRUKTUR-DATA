#include <iostream>
#include <string>
#include "mll.h"

using namespace std;

// =========================================================================
// HELPER INPUT CONSOLE (TANPA BREAK / RETURN DI DALAM LOOP)
// =========================================================================

// I.S. : prompt terdefinisi.
// F.S. : Mengembalikan bilangan bulat valid yang dimasukkan pengguna.
int bacaInt(string prompt) {
    int nilai = 0;
    bool valid = false;
    while (!valid) {
        cout << prompt;
        if (cin >> nilai) {
            valid = true;
            string buang;
            getline(cin, buang);
        } else {
            cout << "  [!] Input harus berupa angka bulat. Coba lagi." << endl;
            cin.clear();
            string buang;
            getline(cin, buang);
        }
    }
    return nilai;
}

// I.S. : prompt terdefinisi.
// F.S. : Mengembalikan bilangan long long valid yang dimasukkan pengguna.
long long bacaLongLong(string prompt) {
    long long nilai = 0;
    bool valid = false;
    while (!valid) {
        cout << prompt;
        if (cin >> nilai) {
            valid = true;
            string buang;
            getline(cin, buang);
        } else {
            cout << "  [!] Input harus berupa angka. Coba lagi." << endl;
            cin.clear();
            string buang;
            getline(cin, buang);
        }
    }
    return nilai;
}

// I.S. : prompt terdefinisi.
// F.S. : Mengembalikan satu baris teks (boleh mengandung spasi).
string bacaTeks(string prompt) {
    string teks = "";
    cout << prompt;
    getline(cin, teks);
    return teks;
}

// =========================================================================
// SUB-MENU APLIKASI CONSOLE
// =========================================================================

// I.S. : LS dan T terdefinisi.
// F.S. : Menjalankan operasi manajemen Seniman (Parent DLL).
void menuManajemenSeniman(ListSeniman &LS, BST &T) {
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU 1: MANAJEMEN SENIMAN (PARENT - DLL) ---" << endl;
        cout << "1. Tambah Seniman (Insert Last)" << endl;
        cout << "2. Cari Seniman berdasarkan ID" << endl;
        cout << "3. Hapus Seniman (+ Relasi & Sinkron BST)" << endl;
        cout << "4. Hapus Satu Karya Tertentu (+ Sinkron BST)" << endl;
        cout << "5. Tampilkan Semua Seniman & Karyanya (Parent -> Child)" << endl;
        cout << "6. Hitung Jumlah Karya Milik Seniman" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        pilih = bacaInt("Pilih sub-menu: ");

        if (pilih == 1) {
            InfotypeSeniman x;
            x.idSeniman = bacaTeks("  ID Seniman (mis. SN-05) : ");
            if (searchSeniman(LS, x.idSeniman) != nullptr) {
                cout << "[GAGAL] ID Seniman " << x.idSeniman << " sudah terdaftar." << endl;
            } else {
                x.nama = bacaTeks("  Nama Lengkap            : ");
                x.aliranSeni = bacaTeks("  Aliran Seni             : ");
                x.kotaAsal = bacaTeks("  Kota Asal               : ");
                insertLastSeniman(LS, allocateSeniman(x));
                cout << "[OK] Seniman " << x.nama << " berhasil ditambahkan (Insert Last DLL)." << endl;
            }
        } else if (pilih == 2) {
            string id = bacaTeks("  Masukkan ID Seniman: ");
            adrSeniman S = searchSeniman(LS, id);
            if (S == nullptr) {
                cout << "[INFO] Seniman dengan ID " << id << " tidak ditemukan." << endl;
            } else {
                cout << "[DITEMUKAN] [" << S->info.idSeniman << "] " << S->info.nama
                     << " | Aliran: " << S->info.aliranSeni
                     << " | Asal: " << S->info.kotaAsal
                     << " | Jumlah Karya: " << countKaryaBySeniman(S) << endl;
            }
        } else if (pilih == 3) {
            string id = bacaTeks("  Masukkan ID Seniman yang akan dihapus: ");
            bool sukses = false;
            hapusSenimanDanSinkronBST(LS, T, id, sukses);
        } else if (pilih == 4) {
            string idKarya = bacaTeks("  Masukkan ID Karya yang akan dihapus: ");
            bool sukses = false;
            hapusKaryaDanSinkronBST(LS, T, idKarya, sukses);
        } else if (pilih == 5) {
            showAllSenimanDenganPameran(LS);
        } else if (pilih == 6) {
            string id = bacaTeks("  Masukkan ID Seniman: ");
            adrSeniman S = searchSeniman(LS, id);
            if (S == nullptr) {
                cout << "[INFO] Seniman tidak ditemukan." << endl;
            } else {
                cout << "[INFO] Seniman " << S->info.nama << " memiliki "
                     << countKaryaBySeniman(S) << " karya terdaftar." << endl;
            }
        } else if (pilih != 0) {
            cout << "[!] Pilihan tidak valid." << endl;
        }
    }
}

// I.S. : LS, LP, dan T terdefinisi.
// F.S. : Menjalankan operasi manajemen Pameran (Child SLL).
void menuManajemenPameran(ListSeniman &LS, ListPameran &LP, BST &T) {
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU 2: MANAJEMEN PAMERAN (CHILD - SLL) ---" << endl;
        cout << "1. Tambah Pameran (Insert First)" << endl;
        cout << "2. Cari Pameran berdasarkan Kode" << endl;
        cout << "3. Hapus Pameran (+ Relasi & Sinkron BST)" << endl;
        cout << "4. Tampilkan Semua Pameran & Senimannya (Child -> Parent)" << endl;
        cout << "5. Cek Relasi Seniman dengan Pameran" << endl;
        cout << "6. Hitung Keterisian Karya pada Pameran" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        pilih = bacaInt("Pilih sub-menu: ");

        if (pilih == 1) {
            InfotypePameran x;
            x.kodePameran = bacaTeks("  Kode Pameran (mis. PM-04) : ");
            if (searchPameran(LP, x.kodePameran) != nullptr) {
                cout << "[GAGAL] Kode Pameran " << x.kodePameran << " sudah terdaftar." << endl;
            } else {
                x.tema = bacaTeks("  Tema Pameran              : ");
                x.tglMulai = bacaTeks("  Tanggal Mulai (YYYY-MM-DD): ");
                x.tglSelesai = bacaTeks("  Tanggal Selesai           : ");
                x.kapasitasKarya = bacaInt("  Kapasitas Maksimal Karya  : ");
                if (x.kapasitasKarya <= 0) {
                    cout << "[GAGAL] Kapasitas karya harus lebih dari 0." << endl;
                } else {
                    insertFirstPameran(LP, allocatePameran(x));
                    cout << "[OK] Pameran " << x.tema << " berhasil ditambahkan (Insert First SLL)." << endl;
                }
            }
        } else if (pilih == 2) {
            string kode = bacaTeks("  Masukkan Kode Pameran: ");
            adrPameran P = searchPameran(LP, kode);
            if (P == nullptr) {
                cout << "[INFO] Pameran dengan kode " << kode << " tidak ditemukan." << endl;
            } else {
                int terisi = countKaryaByPameran(LS, P);
                cout << "[DITEMUKAN] [" << P->info.kodePameran << "] " << P->info.tema
                     << " | Jadwal: " << P->info.tglMulai << " s/d " << P->info.tglSelesai
                     << " | Kapasitas: " << terisi << "/" << P->info.kapasitasKarya << endl;
            }
        } else if (pilih == 3) {
            string kode = bacaTeks("  Masukkan Kode Pameran yang akan dihapus: ");
            bool sukses = false;
            hapusPameranDanSinkronBST(LS, LP, T, kode, sukses);
        } else if (pilih == 4) {
            showAllPameranDenganSeniman(LS, LP);
        } else if (pilih == 5) {
            string idS = bacaTeks("  Masukkan ID Seniman   : ");
            string kodeP = bacaTeks("  Masukkan Kode Pameran : ");
            if (isBerelasi(LS, idS, kodeP)) {
                cout << "[HASIL] Seniman " << idS << " BERELASI (memiliki karya) di pameran " << kodeP << "." << endl;
            } else {
                cout << "[HASIL] Seniman " << idS << " TIDAK berelasi dengan pameran " << kodeP << "." << endl;
            }
        } else if (pilih == 6) {
            string kode = bacaTeks("  Masukkan Kode Pameran: ");
            adrPameran P = searchPameran(LP, kode);
            if (P == nullptr) {
                cout << "[INFO] Pameran tidak ditemukan." << endl;
            } else {
                cout << "[INFO] Pameran " << P->info.tema << " terisi "
                     << countKaryaByPameran(LS, P) << "/" << P->info.kapasitasKarya << " karya." << endl;
            }
        } else if (pilih != 0) {
            cout << "[!] Pilihan tidak valid." << endl;
        }
    }
}

// I.S. : BST T terdefinisi.
// F.S. : Menjalankan operasi traversal, pencarian harga tepat, dan metrik BST.
void menuKatalogBST(BST T) {
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU 5: KATALOG AKTIF & TRAVERSAL BST ---" << endl;
        cout << "1. In-Order Traversal (Urut Harga Termurah -> Termahal)" << endl;
        cout << "2. Pre-Order Traversal (Root -> Kiri -> Kanan)" << endl;
        cout << "3. Post-Order Traversal (Kiri -> Kanan -> Root)" << endl;
        cout << "4. Cari Karya Berdasarkan Harga Tepat (Tampil Semua Key Kembar)" << endl;
        cout << "5. Info Statistik BST (Min, Max, Height, Jumlah Node Aktif)" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        pilih = bacaInt("Pilih sub-menu: ");

        if (pilih == 1) {
            cout << "\n=== KATALOG KARYA AKTIF (IN-ORDER / URUT HARGA) ===" << endl;
            if (T.root == nullptr) {
                cout << "  (Katalog BST kosong)" << endl;
            } else {
                inOrderBST(T.root);
            }
        } else if (pilih == 2) {
            cout << "\n=== KATALOG KARYA AKTIF (PRE-ORDER) ===" << endl;
            if (T.root == nullptr) {
                cout << "  (Katalog BST kosong)" << endl;
            } else {
                preOrderBST(T.root);
            }
        } else if (pilih == 3) {
            cout << "\n=== KATALOG KARYA AKTIF (POST-ORDER) ===" << endl;
            if (T.root == nullptr) {
                cout << "  (Katalog BST kosong)" << endl;
            } else {
                postOrderBST(T.root);
            }
        } else if (pilih == 4) {
            long long target = bacaLongLong("  Masukkan harga yang dicari (Rp): ");
            int jumlah = 0;
            cout << "\n=== HASIL PENCARIAN HARGA " << formatRupiah(target) << " ===" << endl;
            searchBSTByHarga(T.root, target, jumlah);
            if (jumlah == 0) {
                cout << "  (Tidak ada karya tersedia dengan harga tersebut)" << endl;
            } else {
                cout << "  Total ditemukan: " << jumlah << " karya." << endl;
            }
        } else if (pilih == 5) {
            cout << "\n=== STATISTIK BINARY SEARCH TREE (KATALOG AKTIF) ===" << endl;
            cout << "  Jumlah Node Aktif : " << countNodeBST(T.root) << endl;
            cout << "  Tinggi Pohon      : " << heightBST(T.root) << endl;
            adrBST mn = findMinBST(T.root);
            adrBST mx = findMaxBST(T.root);
            if (mn != nullptr && mx != nullptr) {
                cout << "  Root Saat Ini     : [" << T.root->info.idKarya << "] "
                     << T.root->info.judulKarya << " (" << formatRupiah(T.root->info.harga) << ")" << endl;
                cout << "  Harga Termurah    : [" << mn->info.idKarya << "] "
                     << mn->info.judulKarya << " (" << formatRupiah(mn->info.harga) << ")" << endl;
                cout << "  Harga Termahal    : [" << mx->info.idKarya << "] "
                     << mx->info.judulKarya << " (" << formatRupiah(mx->info.harga) << ")" << endl;
            } else {
                cout << "  (BST masih kosong)" << endl;
            }
        } else if (pilih != 0) {
            cout << "[!] Pilihan tidak valid." << endl;
        }
    }
}

// I.S. : LS, LP, dan persenKomisi terdefinisi.
// F.S. : Menjalankan tiga fitur eksplorasi & analitik galeri.
void menuEksplorasi(ListSeniman LS, ListPameran LP, double persenKomisi) {
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU 8: FITUR EKSPLORASI & ANALITIK ---" << endl;
        cout << "1. Rekap Komisi Galeri (20%) & Hak Seniman (80%) per Pameran" << endl;
        cout << "2. Rekomendasi Karya Tersedia dengan Aliran Seni Sama" << endl;
        cout << "3. Statistik Rata-Rata Harga per Aliran Seni (Tanpa STL)" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        pilih = bacaInt("Pilih sub-menu: ");

        if (pilih == 1) {
            rekapKomisiGaleri(LS, LP, persenKomisi);
        } else if (pilih == 2) {
            string aliran = bacaTeks("  Masukkan Aliran Seni (mis. Ekspresionisme): ");
            string kecuali = bacaTeks("  Kecualikan ID Karya (kosongkan jika tidak ada): ");
            rekomendasiKaryaAliran(LS, aliran, kecuali);
        } else if (pilih == 3) {
            statistikHargaPerAliran(LS);
        } else if (pilih != 0) {
            cout << "[!] Pilihan tidak valid." << endl;
        }
    }
}

// I.S. : LS, LP, dan T terdefinisi (boleh sudah terisi data sebelumnya).
// F.S. : Memuat 4 seniman, 3 pameran, dan 7 karya (termasuk key kembar Rp 15.000.000
//        dengan struktur BST sesuai Gambar 3.2 agar siap uji delete 2 anak harga kembar).
void muatDataSimulasi(ListSeniman &LS, ListPameran &LP, BST &T) {
    if (LS.first != nullptr || LP.first != nullptr || T.root != nullptr) {
        destroyBST(T.root);
        destroyAllMLL(LS, LP);
        cout << "[INFO] Data lama dibersihkan sebelum memuat data simulasi baru." << endl;
    }

    // 4 Seniman (Insert Last DLL)
    insertLastSeniman(LS, allocateSeniman({"SN-01", "Affandi", "Ekspresionisme", "Cirebon"}));
    insertLastSeniman(LS, allocateSeniman({"SN-02", "Raden Saleh", "Romantisme", "Semarang"}));
    insertLastSeniman(LS, allocateSeniman({"SN-03", "Nyoman Nuarta", "Kontemporer", "Bali"}));
    insertLastSeniman(LS, allocateSeniman({"SN-04", "Hendra Gunawan", "Ekspresionisme", "Bandung"}));

    // 3 Pameran (Insert First SLL -> urutan akhir: PM-01, PM-02, PM-03)
    // PM-01 diberi kapasitas 2 agar langsung bisa dipakai uji kasus batas kapasitas penuh
    insertFirstPameran(LP, allocatePameran({"PM-03", "Neo-Klasik", "2026-12-10", "2026-12-25", 5}));
    insertFirstPameran(LP, allocatePameran({"PM-02", "Modernisme", "2026-11-20", "2026-12-05", 5}));
    insertFirstPameran(LP, allocatePameran({"PM-01", "Nusantara", "2026-11-01", "2026-11-15", 2}));

    // 7 Karya (urutan insert membentuk BST Gambar 3.2: Root K01 = 15 jt punya 2 anak + key kembar K03 = 15 jt)
    bool ok = false;
    cout << "\n=== MEMUAT DATA SIMULASI GALERI SENI ===" << endl;
    daftarkanKaryaKePameran(LS, LP, T, "SN-01", "PM-01", "K01", "Matahari Pagi",  15000000, ok);
    daftarkanKaryaKePameran(LS, LP, T, "SN-03", "PM-02", "K04", "Harmoni Garuda",  8500000, ok);
    daftarkanKaryaKePameran(LS, LP, T, "SN-01", "PM-02", "K05", "Senja Kota",     22000000, ok);
    daftarkanKaryaKePameran(LS, LP, T, "SN-04", "PM-03", "K06", "Sketsa Desa",     5000000, ok);
    daftarkanKaryaKePameran(LS, LP, T, "SN-04", "PM-03", "K07", "Taman Bunga",    12000000, ok);
    daftarkanKaryaKePameran(LS, LP, T, "SN-02", "PM-01", "K03", "Badai Laut",     15000000, ok);
    daftarkanKaryaKePameran(LS, LP, T, "SN-03", "PM-03", "K08", "Abstrak Emas",   30000000, ok);
    cout << "[OK] Data simulasi siap (4 Seniman, 3 Pameran, 7 Karya; K01 & K03 harga kembar Rp 15.000.000)." << endl;
}

// =========================================================================
// PROGRAM UTAMA
// =========================================================================
int main() {
    ListSeniman LS;
    ListPameran LP;
    BST T;
    const double PERSEN_KOMISI = 0.20;

    createListSeniman(LS);
    createListPameran(LP);

    // 1. Tes Insert Last Seniman (DLL Parent)
    insertLastSeniman(LS, allocateSeniman({"SN-01", "Affandi", "Ekspresionisme", "Cirebon"}));
    insertLastSeniman(LS, allocateSeniman({"SN-02", "Raden Saleh", "Romantisme", "Semarang"}));
    insertLastSeniman(LS, allocateSeniman({"SN-03", "Nyoman Nuarta", "Kontemporer", "Bali"}));

    // 2. Tes Insert First Pameran (SLL Child)
    insertFirstPameran(LP, allocatePameran({"PM-02", "Modernisme", "2026-11-20", "2026-12-05", 5}));
    insertFirstPameran(LP, allocatePameran({"PM-01", "Nusantara", "2026-11-01", "2026-11-15", 5}));

    // 3. Tes Insert Last Relasi Karya (MLL-01 dengan harga kembar Rp 15 juta)
    adrSeniman s1 = searchSeniman(LS, "SN-01");
    adrSeniman s2 = searchSeniman(LS, "SN-02");
    adrSeniman s3 = searchSeniman(LS, "SN-03");
    adrPameran p1 = searchPameran(LP, "PM-01");
    adrPameran p2 = searchPameran(LP, "PM-02");

    if (s1 != nullptr && p1 != nullptr && p2 != nullptr) {
        insertLastRelasi(s1, allocateRelasi("K01", "Matahari Pagi", 15000000, false, p1));
        insertLastRelasi(s1, allocateRelasi("K02", "Perahu Nelayan", 22000000, false, p2));
    }
    if (s2 != nullptr && p1 != nullptr) {
        insertLastRelasi(s2, allocateRelasi("K03", "Badai Laut", 15000000, false, p1));
    }
    if (s3 != nullptr && p2 != nullptr) {
        insertLastRelasi(s3, allocateRelasi("K04", "Harmoni Garuda", 8500000, false, p2));
    }

    showAllSenimanDenganPameran(LS);
    showAllPameranDenganSeniman(LS, LP);

    // 4. Tes pointer DLL, cek relasi, & cari karya global
    cout << "\n[Tes DLL] First: " << LS.first->info.nama
         << " | Last: " << LS.last->info.nama << endl;
    cout << "[Tes Relasi] SN-01 di PM-01 : "
         << (isBerelasi(LS, "SN-01", "PM-01") ? "Berelasi" : "Tidak Berelasi") << endl;

    adrSeniman owner = nullptr;
    adrRelasi karya = nullptr;
    bool found = false;
    findKaryaGlobal(LS, "K03", owner, karya, found);
    if (found) {
        cout << "[Tes Cari Karya] " << karya->judulKarya
             << " milik " << owner->info.nama
             << " (" << formatRupiah(karya->harga) << ")" << endl;
    }

    // 5. Tes hapus satu relasi (K02) dan hapus Seniman terakhir di DLL (SN-03)
    adrRelasi hapusR = nullptr;
    deleteRelasi(s1, "K02", hapusR);
    if (hapusR != nullptr) {
        cout << "[Tes Delete Relasi] Karya " << hapusR->judulKarya << " dihapus." << endl;
        delete hapusR;
    }

    bool okDel = false;
    deleteSeniman(LS, "SN-03", okDel);
    if (okDel) {
        cout << "[Tes Delete Seniman DLL] SN-03 dihapus. Last sekarang: "
             << LS.last->info.nama << endl;
    }

    showAllSenimanDenganPameran(LS);

    destroyAllMLL(LS, LP);
    return 0;
}