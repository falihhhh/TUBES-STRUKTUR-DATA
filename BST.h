#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include "mll.h"

using namespace std;

// 1. DEFINISI TIPE DATA BENTUKAN BST KATALOG KARYA AKTIF
struct InfotypeKaryaBST {
    long long harga;        // Key utama BST (Rupiah)
    string idKarya;         // Key sekunder (pembeda key kembar)
    string judulKarya;
    string idSeniman;
    string namaSeniman;
    string aliranSeni;
    string kodePameran;
    string temaPameran;
    adrRelasi relasiRef;    // Referensi langsung ke relasi MLL-01
};

struct NodeBST;
typedef NodeBST* adrBST;

struct NodeBST {
    InfotypeKaryaBST info;
    adrBST left;
    adrBST right;
};

struct BST {
    adrBST root;
};

// 2. STRUKTUR BANTU STATISTIK ALIRAN SENI (TANPA STL)
struct ElmStatAliran;
typedef ElmStatAliran* adrStatAliran;

struct ElmStatAliran {
    string aliranSeni;
    long long totalHarga;
    int jumlahKarya;
    adrStatAliran next;
};

// 3. OPERASI PRIMITIF BST
void createBST(BST &T);
adrBST allocateBST(InfotypeKaryaBST x);
void insertBST(adrBST &root, adrBST nodeBaru);
void searchBSTByHarga(adrBST root, long long harga, int &jumlah);
adrBST findMinBST(adrBST root);
adrBST findMaxBST(adrBST root);
void deleteBSTByHargaDanID(adrBST &root, long long harga, string idKarya, bool &ok);

void cetakInfoKaryaBST(InfotypeKaryaBST k);
void inOrderBST(adrBST root);
void preOrderBST(adrBST root);
void postOrderBST(adrBST root);

int heightBST(adrBST root);
int countNodeBST(adrBST root);
void destroyBST(adrBST &root);

// 4. SINKRONISASI HAPUS MLL-01 & BST
void hapusKaryaDanSinkronBST(ListSeniman &LS, BST &T, string idKarya, bool &sukses);
void hapusSenimanDanSinkronBST(ListSeniman &LS, BST &T, string idSeniman, bool &sukses);
void hapusPameranDanSinkronBST(ListSeniman &LS, ListPameran &LP, BST &T, string kodePameran, bool &sukses);

// 5. EMPAT FUNGSIONALITAS KHUSUS WAJIB (TOPIK 9)
void daftarkanKaryaKePameran(ListSeniman &LS, ListPameran LP, BST &T,
                             string idSeniman, string kodePameran, string idKarya,
                             string judulKarya, long long harga, bool &sukses);

void tampilkanKaryaRentangHarga(adrBST root, long long minHarga,
                                long long maxHarga, int &jumlahTampil);

void catatPenjualanKarya(ListSeniman &LS, BST &T, string idKarya,
                         double persenKomisi, bool &sukses);

void tampilkanPerformaTerbaik(ListSeniman LS, ListPameran LP);

// 6. TIGA FUNGSIONALITAS SARAN / EKSPLORASI
void rekapKomisiGaleri(ListSeniman LS, ListPameran LP, double persenKomisi);
void rekomendasiKaryaAliran(ListSeniman LS, string aliranTarget, string kecualikanID);
void statistikHargaPerAliran(ListSeniman LS);

#endif