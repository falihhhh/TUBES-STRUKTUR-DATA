#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ==========================================================
// TIPE DATA BENTUKAN MULTI LINKED LIST MODEL MLL-01 (M-N)
// Parent : Seniman  (Insert Last)
// Child  : Pameran  (Insert First)
// Relasi : Karya Seni di dalam Parent (Insert Last)
// ==========================================================

// --- 1. Child: Pameran ---
struct InfotypePameran {
    string kodePameran;
    string tema;
    string tglMulai;
    string tglSelesai;
    int kapasitasKarya;
};

struct ElmPameran;
typedef ElmPameran* adrPameran;

struct ElmPameran {
    InfotypePameran info;
    adrPameran next;
};

struct ListPameran {
    adrPameran first;
};

// --- 2. Relasi: Karya Seni (List Relasi di dalam Parent) ---
struct InfotypeRelasi {
    string idKarya;
    string judulKarya;
    long long harga;
    bool statusTerjual; // false = Tersedia, true = Terjual
};

struct ElmRelasi;
typedef ElmRelasi* adrRelasi;

struct ElmRelasi {
    InfotypeRelasi info;
    adrPameran pameran; // Pointer menunjuk elemen Child (Pameran)
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

// --- 3. Parent: Seniman ---
struct InfotypeSeniman {
    string idSeniman;
    string nama;
    string aliranSeni;
    string kotaAsal;
};

struct ElmSeniman;
typedef ElmSeniman* adrSeniman;

struct ElmSeniman {
    InfotypeSeniman info;
    ListRelasi relasi; // Sub-list relasi karya milik seniman (MLL-01)
    adrSeniman next;
};

struct ListSeniman {
    adrSeniman first;
};

// ==========================================================
// HELPER FORMATTER
// ==========================================================

string formatRupiah(long long nominal);

// ==========================================================
// OPERASI PRIMITIF LIST SENIMAN (PARENT)
// ==========================================================

void createListSeniman(ListSeniman &LS);

adrSeniman allocateSeniman(InfotypeSeniman x);

void insertLastSeniman(ListSeniman &LS, adrSeniman S);

adrSeniman searchSeniman(ListSeniman LS, string idSeniman);

void removeSenimanNode(ListSeniman &LS, string idSeniman, adrSeniman &S);

// ==========================================================
// OPERASI PRIMITIF LIST PAMERAN (CHILD)
// ==========================================================

void createListPameran(ListPameran &LP);

adrPameran allocatePameran(InfotypePameran x);

void insertFirstPameran(ListPameran &LP, adrPameran P);

adrPameran searchPameran(ListPameran LP, string kodePameran);

void removePameranNode(ListPameran &LP, string kodePameran, adrPameran &P);

// ==========================================================
// OPERASI PRIMITIF LIST RELASI (KARYA SENI DI DALAM PARENT)
// ==========================================================

void createListRelasi(ListRelasi &LR);

adrRelasi allocateRelasi(InfotypeRelasi x, adrPameran P);

void insertLastRelasi(ListRelasi &LR, adrRelasi R);

adrRelasi searchRelasiByID(ListRelasi LR, string idKarya);

void deleteRelasi(ListRelasi &LR, string idKarya, adrRelasi &R);

// ==========================================================
// OPERASI UMUM MLL (PENCARIAN, CEK RELASI, TAMPIL, HITUNG)
// ==========================================================

void findKaryaGlobal(ListSeniman LS, string idKarya, adrSeniman &owner, adrRelasi &karya, bool &found);

bool isBerelasi(ListSeniman LS, string idSeniman, string kodePameran);

int countKaryaBySeniman(adrSeniman S);

int countKaryaByPameran(ListSeniman LS, adrPameran P);

void showAllSenimanDenganPameran(ListSeniman LS);

void showAllPameranDenganSeniman(ListSeniman LS, ListPameran LP);

void destroyAllMLL(ListSeniman &LS, ListPameran &LP);

#endif