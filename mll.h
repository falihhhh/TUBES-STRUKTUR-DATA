#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

// =========================================================================
// 1. CHILD: PAMERAN (Singly Linked List / SLL)
// =========================================================================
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

// =========================================================================
// 2. RELASI: KARYA SENI DI DALAM PARENT (MLL-01)
//    Tanpa struct ListRelasi & InfotypeRelasi; atribut karya langsung di node
// =========================================================================
struct ElmRelasi;
typedef ElmRelasi* adrRelasi;

struct ElmRelasi {
    string idKarya;        // Pembeda unik untuk key kembar di BST nanti
    string judulKarya;
    long long harga;       // Harga dalam Rupiah
    bool statusTerjual;    // false = Tersedia, true = Terjual
    adrPameran pameran;    // Pointer menunjuk elemen Child (Pameran)
    adrRelasi next;
};

// =========================================================================
// 3. PARENT: SENIMAN (Doubly Linked List / DLL)
// =========================================================================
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
    adrRelasi firstRelasi; // Langsung menunjuk elemen relasi pertama (MLL-01)
    adrSeniman next;
    adrSeniman prev;
};

struct ListSeniman {
    adrSeniman first;
    adrSeniman last;
};

// =========================================================================
// HELPER FORMATTER
// =========================================================================
string formatRupiah(long long nominal);

// =========================================================================
// DEKLARASI OPERASI PRIMITIF MLL-01
// =========================================================================

// Create List
void createListSeniman(ListSeniman &LS);
void createListPameran(ListPameran &LP);

// Alokasi Elemen
adrSeniman allocateSeniman(InfotypeSeniman x);
adrPameran allocatePameran(InfotypePameran x);
adrRelasi allocateRelasi(string idKarya, string judulKarya, long long harga,
                         bool statusTerjual, adrPameran P);

// Insert (Metode Berbeda: Parent Insert Last, Child Insert First, Relasi Insert Last)
void insertLastSeniman(ListSeniman &LS, adrSeniman S);
void insertFirstPameran(ListPameran &LP, adrPameran P);
void insertLastRelasi(adrSeniman S, adrRelasi R);

// Search & Cek Relasi
adrSeniman searchSeniman(ListSeniman LS, string idSeniman);
adrPameran searchPameran(ListPameran LP, string kodePameran);
bool isBerelasi(ListSeniman LS, string idSeniman, string kodePameran);
void findKaryaGlobal(ListSeniman LS, string idKarya, adrSeniman &owner,
                     adrRelasi &karya, bool &found);

// Delete
void deleteRelasi(adrSeniman S, string idKarya, adrRelasi &R);
void deleteSeniman(ListSeniman &LS, string idSeniman, bool &sukses);
void deletePameran(ListSeniman &LS, ListPameran &LP, string kodePameran, bool &sukses);

// Hitung & Tampilkan
int countKaryaBySeniman(adrSeniman S);
int countKaryaByPameran(ListSeniman LS, adrPameran P);
void showAllSenimanDenganPameran(ListSeniman LS);
void showAllPameranDenganSeniman(ListSeniman LS, ListPameran LP);

// Bersihkan Memori
void destroyAllMLL(ListSeniman &LS, ListPameran &LP);

#endif