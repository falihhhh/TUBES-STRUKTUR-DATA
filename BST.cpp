#include "BST.h"

// =========================================================================
// 1. OPERASI PRIMITIF BINARY SEARCH TREE (BST)
// =========================================================================

// I.S. : BST T belum terinisialisasi.
// F.S. : Terbentuk BST kosong dengan T.root = nullptr.
void createBST(BST &T) {
    T.root = nullptr;
}

// I.S. : Data katalog karya x terdefinisi.
// F.S. : Mengembalikan alamat NodeBST baru dengan left = nullptr dan right = nullptr.
adrBST allocateBST(InfotypeKaryaBST x) {
    adrBST P = new NodeBST;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

// I.S. : root mungkin kosong; nodeBaru adalah node katalog karya yang akan disisipkan.
// F.S. : nodeBaru disisipkan ke BST sesuai aturan key harga:
//        harga < root masuk subtree kiri; harga >= root (termasuk key kembar) masuk subtree kanan.
void insertBST(adrBST &root, adrBST nodeBaru) {
    if (nodeBaru != nullptr) {
        if (root == nullptr) {
            root = nodeBaru;
        } else if (nodeBaru->info.harga < root->info.harga) {
            insertBST(root->left, nodeBaru);
        } else {
            insertBST(root->right, nodeBaru);
        }
    }
}

// I.S. : Data karya k terdefinisi.
// F.S. : Menampilkan satu baris ringkasan katalog karya BST ke layar.
void cetakInfoKaryaBST(InfotypeKaryaBST k) {
    cout << "  [" << k.idKarya << "] " << k.judulKarya
         << " | " << formatRupiah(k.harga)
         << " | Seniman: " << k.namaSeniman << " (" << k.idSeniman << ", " << k.aliranSeni << ")"
         << " | Pameran: " << k.kodePameran << " (" << k.temaPameran << ")" << endl;
}

// I.S. : root, target harga, dan jumlah (bernilai awal 0) terdefinisi.
// F.S. : Menampilkan seluruh karya dengan harga cocok (termasuk key kembar di subtree kanan)
//        dan mengembalikan total temuan melalui parameter jumlah.
void searchBSTByHarga(adrBST root, long long harga, int &jumlah) {
    if (root != nullptr) {
        if (harga < root->info.harga) {
            searchBSTByHarga(root->left, harga, jumlah);
        } else if (harga > root->info.harga) {
            searchBSTByHarga(root->right, harga, jumlah);
        } else {
            cetakInfoKaryaBST(root->info);
            jumlah = jumlah + 1;
            // Tetap telusuri subtree kanan karena key kembar selalu masuk kanan (>=)
            searchBSTByHarga(root->right, harga, jumlah);
        }
    }
}

// I.S. : root mungkin kosong.
// F.S. : Mengembalikan alamat node dengan harga terkecil (paling kiri), atau nullptr jika kosong.
adrBST findMinBST(adrBST root) {
    adrBST curr = root;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

// I.S. : root mungkin kosong.
// F.S. : Mengembalikan alamat node dengan harga terbesar (paling kanan), atau nullptr jika kosong.
adrBST findMaxBST(adrBST root) {
    adrBST curr = root;
    while (curr != nullptr && curr->right != nullptr) {
        curr = curr->right;
    }
    return curr;
}

// I.S. : root, pasangan (harga, idKarya), dan ok (awal false) terdefinisi.
// F.S. : Jika node dengan pasangan (harga, idKarya) ditemukan, node dihapus dari BST
//        (menangani 0 anak, 1 anak, dan 2 anak via In-Order Successor agar aturan key kembar
//        tetap terjaga) dan ok = true; jika tidak ditemukan, pohon tidak berubah dan ok = false.
void deleteBSTByHargaDanID(adrBST &root, long long harga, string idKarya, bool &ok) {
    if (root != nullptr) {
        if (harga < root->info.harga) {
            deleteBSTByHargaDanID(root->left, harga, idKarya, ok);
        } else if (harga > root->info.harga) {
            deleteBSTByHargaDanID(root->right, harga, idKarya, ok);
        } else {
            if (root->info.idKarya != idKarya) {
                // Harga cocok tetapi ID berbeda -> cari duplikatnya di subtree kanan
                deleteBSTByHargaDanID(root->right, harga, idKarya, ok);
            } else {
                ok = true;
                if (root->left == nullptr && root->right == nullptr) {
                    // Kasus 1: Node daun (0 anak)
                    delete root;
                    root = nullptr;
                } else if (root->left == nullptr) {
                    // Kasus 2a: Hanya punya anak kanan
                    adrBST hapus = root;
                    root = root->right;
                    delete hapus;
                } else if (root->right == nullptr) {
                    // Kasus 2b: Hanya punya anak kiri
                    adrBST hapus = root;
                    root = root->left;
                    delete hapus;
                } else {
                    // Kasus 3: Punya 2 anak -> ganti dengan In-Order Successor (min subtree kanan)
                    adrBST succ = findMinBST(root->right);
                    root->info = succ->info;
                    bool dummyOk = false;
                    deleteBSTByHargaDanID(root->right, succ->info.harga, succ->info.idKarya, dummyOk);
                }
            }
        }
    }
}

// I.S. : root terdefinisi.
// F.S. : Menampilkan seluruh node katalog BST secara In-Order (terurut harga menaik).
void inOrderBST(adrBST root) {
    if (root != nullptr) {
        inOrderBST(root->left);
        cetakInfoKaryaBST(root->info);
        inOrderBST(root->right);
    }
}

// I.S. : root terdefinisi.
// F.S. : Menampilkan seluruh node katalog BST secara Pre-Order (Root -> Kiri -> Kanan).
void preOrderBST(adrBST root) {
    if (root != nullptr) {
        cetakInfoKaryaBST(root->info);
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

// I.S. : root terdefinisi.
// F.S. : Menampilkan seluruh node katalog BST secara Post-Order (Kiri -> Kanan -> Root).
void postOrderBST(adrBST root) {
    if (root != nullptr) {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cetakInfoKaryaBST(root->info);
    }
}

// I.S. : root terdefinisi.
// F.S. : Mengembalikan tinggi BST (-1 jika kosong, 0 jika hanya 1 node/daun).
int heightBST(adrBST root) {
    if (root == nullptr) {
        return -1;
    }
    int tinggiKiri = heightBST(root->left);
    int tinggiKanan = heightBST(root->right);
    if (tinggiKiri > tinggiKanan) {
        return tinggiKiri + 1;
    }
    return tinggiKanan + 1;
}

// I.S. : root terdefinisi.
// F.S. : Mengembalikan jumlah total node karya aktif di dalam BST.
int countNodeBST(adrBST root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNodeBST(root->left) + countNodeBST(root->right);
}

// I.S. : root terdefinisi.
// F.S. : Seluruh node BST didealokasi secara Post-Order dan root menjadi nullptr.
void destroyBST(adrBST &root) {
    if (root != nullptr) {
        destroyBST(root->left);
        destroyBST(root->right);
        delete root;
        root = nullptr;
    }
}

// =========================================================================
// 2. SINKRONISASI PENGHAPUSAN MLL-01 & BST
// =========================================================================

// I.S. : LS, T, dan idKarya terdefinisi.
// F.S. : Jika karya ditemukan, node di BST (jika masih tersedia) dihapus terlebih dahulu,
//        kemudian relasi karya dihapus dari MLL-01 dan sukses = true.
void hapusKaryaDanSinkronBST(ListSeniman &LS, BST &T, string idKarya, bool &sukses) {
    sukses = false;
    adrSeniman owner = nullptr;
    adrRelasi karya = nullptr;
    bool found = false;

    findKaryaGlobal(LS, idKarya, owner, karya, found);
    if (!found) {
        cout << "[GAGAL] Karya dengan ID " << idKarya << " tidak ditemukan." << endl;
    } else {
        if (!karya->statusTerjual) {
            bool okBST = false;
            deleteBSTByHargaDanID(T.root, karya->harga, karya->idKarya, okBST);
        }
        adrRelasi lepas = nullptr;
        deleteRelasi(owner, idKarya, lepas);
        if (lepas != nullptr) {
            cout << "[OK] Karya [" << lepas->idKarya << "] " << lepas->judulKarya
                 << " berhasil dihapus dari MLL-01 dan disinkronkan dengan BST." << endl;
            delete lepas;
            sukses = true;
        }
    }
}

// I.S. : LS, T, dan idSeniman terdefinisi.
// F.S. : Jika Seniman ditemukan, seluruh karya aktif miliknya dihapus dari BST terlebih dahulu,
//        lalu Seniman beserta seluruh relasinya dihapus dari DLL LS (sukses = true).
void hapusSenimanDanSinkronBST(ListSeniman &LS, BST &T, string idSeniman, bool &sukses) {
    sukses = false;
    adrSeniman S = searchSeniman(LS, idSeniman);
    if (S == nullptr) {
        cout << "[GAGAL] Seniman dengan ID " << idSeniman << " tidak ditemukan." << endl;
    } else {
        int jumlahHapusBST = 0;
        adrRelasi R = S->firstRelasi;
        while (R != nullptr) {
            if (!R->statusTerjual) {
                bool okBST = false;
                deleteBSTByHargaDanID(T.root, R->harga, R->idKarya, okBST);
                if (okBST) {
                    jumlahHapusBST = jumlahHapusBST + 1;
                }
            }
            R = R->next;
        }
        string namaSimpan = S->info.nama;
        deleteSeniman(LS, idSeniman, sukses);
        if (sukses) {
            cout << "[OK] Seniman " << namaSimpan << " (" << idSeniman
                 << ") dihapus dari MLL-01 beserta " << jumlahHapusBST
                 << " karya aktif dari BST." << endl;
        }
    }
}

// I.S. : LS, LP, T, dan kodePameran terdefinisi.
// F.S. : Jika Pameran ditemukan, seluruh karya aktif yang menunjuk pameran tersebut dihapus
//        dari BST terlebih dahulu, lalu Pameran dan seluruh relasinya dihapus dari MLL-01 (sukses = true).
void hapusPameranDanSinkronBST(ListSeniman &LS, ListPameran &LP, BST &T,
                               string kodePameran, bool &sukses) {
    sukses = false;
    adrPameran P = searchPameran(LP, kodePameran);
    if (P == nullptr) {
        cout << "[GAGAL] Pameran dengan kode " << kodePameran << " tidak ditemukan." << endl;
    } else {
        int jumlahHapusBST = 0;
        adrSeniman S = LS.first;
        while (S != nullptr) {
            adrRelasi R = S->firstRelasi;
            while (R != nullptr) {
                if (R->pameran == P && !R->statusTerjual) {
                    bool okBST = false;
                    deleteBSTByHargaDanID(T.root, R->harga, R->idKarya, okBST);
                    if (okBST) {
                        jumlahHapusBST = jumlahHapusBST + 1;
                    }
                }
                R = R->next;
            }
            S = S->next;
        }
        string temaSimpan = P->info.tema;
        deletePameran(LS, LP, kodePameran, sukses);
        if (sukses) {
            cout << "[OK] Pameran " << temaSimpan << " (" << kodePameran
                 << ") dihapus dari MLL-01 beserta " << jumlahHapusBST
                 << " karya aktif dari BST." << endl;
        }
    }
}

// =========================================================================
// 3. EMPAT FUNGSIONALITAS KHUSUS WAJIB (TOPIK 9)
// =========================================================================

// WAJIB 1: Registrasi Karya Seniman ke Pameran dengan Validasi Kapasitas
// I.S. : LS, LP, T, idSeniman, kodePameran, idKarya, judulKarya, dan harga terdefinisi.
// F.S. : Jika harga > 0, Seniman & Pameran ditemukan, idKarya unik, dan jumlah karya pameran
//        < kapasitasKarya, karya ditambahkan ke MLL-01 (S->firstRelasi) dan BST T (sukses = true).
//        Jika salah satu validasi gagal, data tidak berubah dan sukses = false.
void daftarkanKaryaKePameran(ListSeniman &LS, ListPameran LP, BST &T,
                             string idSeniman, string kodePameran, string idKarya,
                             string judulKarya, long long harga, bool &sukses) {
    sukses = false;
    adrSeniman S = searchSeniman(LS, idSeniman);
    adrPameran P = searchPameran(LP, kodePameran);

    adrSeniman ownerCek = nullptr;
    adrRelasi karyaCek = nullptr;
    bool idSudahAda = false;
    findKaryaGlobal(LS, idKarya, ownerCek, karyaCek, idSudahAda);

    if (harga <= 0) {
        cout << "[GAGAL] Harga karya harus lebih dari Rp 0." << endl;
    } else if (S == nullptr) {
        cout << "[GAGAL] Seniman dengan ID " << idSeniman << " tidak ditemukan." << endl;
    } else if (P == nullptr) {
        cout << "[GAGAL] Pameran dengan kode " << kodePameran << " tidak ditemukan." << endl;
    } else if (idSudahAda) {
        cout << "[GAGAL] ID Karya " << idKarya << " sudah terdaftar pada sistem." << endl;
    } else {
        int terisi = countKaryaByPameran(LS, P);
        if (terisi >= P->info.kapasitasKarya) {
            cout << "[GAGAL] Kapasitas pameran " << P->info.kodePameran << " (" << P->info.tema
                 << ") sudah penuh (" << terisi << "/" << P->info.kapasitasKarya << ")." << endl;
        } else {
            adrRelasi R = allocateRelasi(idKarya, judulKarya, harga, false, P);
            insertLastRelasi(S, R);

            InfotypeKaryaBST dataBST;
            dataBST.harga = harga;
            dataBST.idKarya = idKarya;
            dataBST.judulKarya = judulKarya;
            dataBST.idSeniman = S->info.idSeniman;
            dataBST.namaSeniman = S->info.nama;
            dataBST.aliranSeni = S->info.aliranSeni;
            dataBST.kodePameran = P->info.kodePameran;
            dataBST.temaPameran = P->info.tema;
            dataBST.relasiRef = R;

            insertBST(T.root, allocateBST(dataBST));
            sukses = true;

            cout << "[OK] Karya [" << idKarya << "] " << judulKarya << " (" << formatRupiah(harga)
                 << ") berhasil didaftarkan ke " << P->info.kodePameran
                 << " (Kapasitas: " << (terisi + 1) << "/" << P->info.kapasitasKarya
                 << ") dan masuk ke MLL-01 & BST." << endl;
        }
    }
}

// WAJIB 2: Pencarian Karya dalam Rentang Harga via Pruning BST
// I.S. : root BST, minHarga <= maxHarga, dan jumlahTampil (awal 0) terdefinisi.
// F.S. : Menampilkan seluruh karya tersedia dalam rentang [minHarga, maxHarga] secara
//        terurut menaik menggunakan pruning (kiri jika harga > minHarga; kanan jika harga <= maxHarga).
void tampilkanKaryaRentangHarga(adrBST root, long long minHarga,
                                long long maxHarga, int &jumlahTampil) {
    if (root != nullptr) {
        if (root->info.harga > minHarga) {
            tampilkanKaryaRentangHarga(root->left, minHarga, maxHarga, jumlahTampil);
        }
        if (root->info.harga >= minHarga && root->info.harga <= maxHarga) {
            cetakInfoKaryaBST(root->info);
            jumlahTampil = jumlahTampil + 1;
        }
        if (root->info.harga <= maxHarga) {
            tampilkanKaryaRentangHarga(root->right, minHarga, maxHarga, jumlahTampil);
        }
    }
}

// WAJIB 3: Pencatatan Penjualan Karya, Ubah Status MLL, Hitung Komisi, & Hapus dari BST
// I.S. : LS, T, idKarya, dan persenKomisi (mis. 0.20) terdefinisi.
// F.S. : Jika karya ditemukan dan masih tersedia, statusTerjual di MLL-01 diubah menjadi true,
//        struk transaksi & komisi dicetak, lalu node karya dihapus dari BST berdasarkan (harga, idKarya).
void catatPenjualanKarya(ListSeniman &LS, BST &T, string idKarya,
                         double persenKomisi, bool &sukses) {
    sukses = false;
    adrSeniman owner = nullptr;
    adrRelasi karya = nullptr;
    bool found = false;

    findKaryaGlobal(LS, idKarya, owner, karya, found);
    if (!found) {
        cout << "[GAGAL] Karya dengan ID " << idKarya << " tidak ditemukan." << endl;
    } else if (karya->statusTerjual) {
        cout << "[GAGAL] Karya [" << idKarya << "] " << karya->judulKarya
             << " sudah berstatus TERJUAL sebelumnya." << endl;
    } else {
        karya->statusTerjual = true;

        long long komisi = (long long)(karya->harga * persenKomisi);
        long long hakSeniman = karya->harga - komisi;

        bool okBST = false;
        deleteBSTByHargaDanID(T.root, karya->harga, karya->idKarya, okBST);

        string kodePam = (karya->pameran != nullptr) ? karya->pameran->info.kodePameran : "-";
        string temaPam = (karya->pameran != nullptr) ? karya->pameran->info.tema : "-";

        cout << "\n-------------------- STRUK PENJUALAN KARYA --------------------" << endl;
        cout << "  ID & Judul Karya  : [" << karya->idKarya << "] " << karya->judulKarya << endl;
        cout << "  Seniman           : " << owner->info.nama << " (" << owner->info.idSeniman << ")" << endl;
        cout << "  Pameran           : " << kodePam << " - " << temaPam << endl;
        cout << "  Harga Jual        : " << formatRupiah(karya->harga) << endl;
        cout << "  Komisi Galeri 20% : " << formatRupiah(komisi) << endl;
        cout << "  Hak Seniman 80%   : " << formatRupiah(hakSeniman) << endl;
        cout << "  Status MLL-01     : TERJUAL (tetap disimpan untuk rekap)" << endl;
        cout << "  Status BST        : " << (okBST ? "Dihapus dari katalog aktif" : "Tidak ada di BST") << endl;
        cout << "---------------------------------------------------------------" << endl;

        sukses = true;
    }
}

// WAJIB 4: Laporan Pameran dengan Total Penjualan Tertinggi & Seniman Terlaris
// I.S. : LS dan LP terdefinisi.
// F.S. : Menampilkan pameran dengan total nilai penjualan (Rupiah) tertinggi
//        serta seniman dengan jumlah karya terjual terbanyak.
void tampilkanPerformaTerbaik(ListSeniman LS, ListPameran LP) {
    cout << "\n=====================================================================" << endl;
    cout << "             LAPORAN PAMERAN & SENIMAN PERFORMA TERBAIK              " << endl;
    cout << "=====================================================================" << endl;

    // 1. Cari Pameran dengan total omzet penjualan tertinggi
    adrPameran bestPameran = nullptr;
    long long maxOmzetPameran = 0;
    int terjualBestPameran = 0;

    adrPameran P = LP.first;
    while (P != nullptr) {
        long long omzet = 0;
        int terjual = 0;
        adrSeniman S = LS.first;
        while (S != nullptr) {
            adrRelasi R = S->firstRelasi;
            while (R != nullptr) {
                if (R->pameran == P && R->statusTerjual) {
                    omzet = omzet + R->harga;
                    terjual = terjual + 1;
                }
                R = R->next;
            }
            S = S->next;
        }
        if (omzet > maxOmzetPameran) {
            maxOmzetPameran = omzet;
            terjualBestPameran = terjual;
            bestPameran = P;
        }
        P = P->next;
    }

    if (bestPameran == nullptr) {
        cout << "  Pameran Terbaik : Belum ada transaksi penjualan tercatat." << endl;
    } else {
        cout << "  Pameran Terbaik : [" << bestPameran->info.kodePameran << "] "
             << bestPameran->info.tema << endl;
        cout << "                    Total Penjualan: " << formatRupiah(maxOmzetPameran)
             << " (" << terjualBestPameran << " karya terjual)" << endl;
    }

    // 2. Cari Seniman dengan jumlah karya terjual terbanyak (tie-break: omzet tertinggi)
    adrSeniman bestSeniman = nullptr;
    int maxTerjualSeniman = 0;
    long long omzetBestSeniman = 0;

    adrSeniman S = LS.first;
    while (S != nullptr) {
        int terjual = 0;
        long long omzet = 0;
        adrRelasi R = S->firstRelasi;
        while (R != nullptr) {
            if (R->statusTerjual) {
                terjual = terjual + 1;
                omzet = omzet + R->harga;
            }
            R = R->next;
        }
        if (terjual > maxTerjualSeniman ||
            (terjual == maxTerjualSeniman && terjual > 0 && omzet > omzetBestSeniman)) {
            maxTerjualSeniman = terjual;
            omzetBestSeniman = omzet;
            bestSeniman = S;
        }
        S = S->next;
    }

    if (bestSeniman == nullptr) {
        cout << "  Seniman Terbaik : Belum ada karya seniman yang terjual." << endl;
    } else {
        cout << "  Seniman Terbaik : [" << bestSeniman->info.idSeniman << "] "
             << bestSeniman->info.nama << " (" << bestSeniman->info.aliranSeni << ")" << endl;
        cout << "                    Karya Terjual  : " << maxTerjualSeniman
             << " karya (Total Omzet: " << formatRupiah(omzetBestSeniman) << ")" << endl;
    }

    cout << "=====================================================================" << endl;
}

// =========================================================================
// 4. TIGA FUNGSIONALITAS SARAN / EKSPLORASI
// =========================================================================

// EKSPLORASI 1: Rekap Komisi Galeri Otomatis (20%) & Hak Seniman (80%) per Pameran
// I.S. : LS, LP, dan persenKomisi (0.20) terdefinisi.
// F.S. : Menampilkan rincian omzet, komisi galeri, dan hak seniman untuk setiap pameran
//        serta akumulasi total keseluruhan galeri.
void rekapKomisiGaleri(ListSeniman LS, ListPameran LP, double persenKomisi) {
    cout << "\n=====================================================================" << endl;
    cout << "               REKAP KOMISI GALERI (20%) PER PAMERAN                 " << endl;
    cout << "=====================================================================" << endl;

    if (LP.first == nullptr) {
        cout << "  (Belum ada data pameran)" << endl;
    } else {
        long long grandOmzet = 0;
        long long grandKomisi = 0;
        long long grandHakSeniman = 0;

        adrPameran P = LP.first;
        while (P != nullptr) {
            long long omzet = 0;
            int jumlahTerjual = 0;
            adrSeniman S = LS.first;
            while (S != nullptr) {
                adrRelasi R = S->firstRelasi;
                while (R != nullptr) {
                    if (R->pameran == P && R->statusTerjual) {
                        omzet = omzet + R->harga;
                        jumlahTerjual = jumlahTerjual + 1;
                    }
                    R = R->next;
                }
                S = S->next;
            }

            long long komisi = (long long)(omzet * persenKomisi);
            long long hakSeniman = omzet - komisi;

            grandOmzet = grandOmzet + omzet;
            grandKomisi = grandKomisi + komisi;
            grandHakSeniman = grandHakSeniman + hakSeniman;

            cout << "  [" << P->info.kodePameran << "] " << P->info.tema
                 << " (Terjual: " << jumlahTerjual << " karya)" << endl;
            cout << "      Omzet: " << formatRupiah(omzet)
                 << " | Komisi Galeri: " << formatRupiah(komisi)
                 << " | Hak Seniman: " << formatRupiah(hakSeniman) << endl;

            P = P->next;
        }

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  TOTAL KESELURUHAN:" << endl;
        cout << "      Total Omzet         : " << formatRupiah(grandOmzet) << endl;
        cout << "      Total Komisi Galeri : " << formatRupiah(grandKomisi) << endl;
        cout << "      Total Hak Seniman   : " << formatRupiah(grandHakSeniman) << endl;
    }
    cout << "=====================================================================" << endl;
}

// EKSPLORASI 2: Rekomendasi Karya Tersedia dengan Aliran Seni Sama
// I.S. : LS, aliranTarget, dan kecualikanID (boleh string kosong) terdefinisi.
// F.S. : Menampilkan seluruh karya berstatus tersedia milik seniman dengan aliranSeni
//        sesuai aliranTarget (kecuali kecualikanID).
void rekomendasiKaryaAliran(ListSeniman LS, string aliranTarget, string kecualikanID) {
    cout << "\n=====================================================================" << endl;
    cout << "         REKOMENDASI KARYA TERSEDIA ALIRAN: " << aliranTarget << endl;
    cout << "=====================================================================" << endl;

    int tampil = 0;
    adrSeniman S = LS.first;
    while (S != nullptr) {
        if (S->info.aliranSeni == aliranTarget) {
            adrRelasi R = S->firstRelasi;
            while (R != nullptr) {
                if (!R->statusTerjual && R->idKarya != kecualikanID) {
                    string kodePam = (R->pameran != nullptr) ? R->pameran->info.kodePameran : "-";
                    string temaPam = (R->pameran != nullptr) ? R->pameran->info.tema : "-";
                    cout << "  -> [" << R->idKarya << "] " << R->judulKarya
                         << " | " << formatRupiah(R->harga)
                         << " | Seniman: " << S->info.nama
                         << " | Pameran: " << kodePam << " (" << temaPam << ")" << endl;
                    tampil = tampil + 1;
                }
                R = R->next;
            }
        }
        S = S->next;
    }

    if (tampil == 0) {
        cout << "  (Tidak ada rekomendasi karya tersedia untuk aliran " << aliranTarget << ")" << endl;
    }
    cout << "=====================================================================" << endl;
}

// EKSPLORASI 3: Statistik Rata-Rata Harga per Aliran Seni (SLL Bantu Murni Tanpa STL)
// I.S. : LS terdefinisi.
// F.S. : Menampilkan jumlah karya, total harga, dan rata-rata harga tiap aliran seni
//        menggunakan linked list bantu ElmStatAliran, lalu mendealokasi seluruh node bantu.
void statistikHargaPerAliran(ListSeniman LS) {
    cout << "\n=====================================================================" << endl;
    cout << "             STATISTIK RATA-RATA HARGA PER ALIRAN SENI               " << endl;
    cout << "=====================================================================" << endl;

    adrStatAliran firstStat = nullptr;
    adrSeniman S = LS.first;
    while (S != nullptr) {
        adrRelasi R = S->firstRelasi;
        while (R != nullptr) {
            adrStatAliran curr = firstStat;
            bool ketemu = false;
            while (curr != nullptr && !ketemu) {
                if (curr->aliranSeni == S->info.aliranSeni) {
                    ketemu = true;
                } else {
                    curr = curr->next;
                }
            }

            if (ketemu) {
                curr->totalHarga = curr->totalHarga + R->harga;
                curr->jumlahKarya = curr->jumlahKarya + 1;
            } else {
                adrStatAliran baru = new ElmStatAliran;
                baru->aliranSeni = S->info.aliranSeni;
                baru->totalHarga = R->harga;
                baru->jumlahKarya = 1;
                baru->next = firstStat;
                firstStat = baru;
            }
            R = R->next;
        }
        S = S->next;
    }

    if (firstStat == nullptr) {
        cout << "  (Belum ada data karya untuk dihitung statistiknya)" << endl;
    } else {
        adrStatAliran curr = firstStat;
        while (curr != nullptr) {
            long long rataRata = curr->totalHarga / curr->jumlahKarya;
            cout << "  Aliran: " << curr->aliranSeni
                 << " | Jumlah Karya: " << curr->jumlahKarya
                 << " | Total: " << formatRupiah(curr->totalHarga)
                 << " | Rata-rata: " << formatRupiah(rataRata) << endl;
            curr = curr->next;
        }
    }

    // Dealokasi seluruh linked list bantu agar tidak ada memory leak
    while (firstStat != nullptr) {
        adrStatAliran hapus = firstStat;
        firstStat = firstStat->next;
        delete hapus;
    }

    cout << "=====================================================================" << endl;
}