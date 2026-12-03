#include <iostream>
#include "mll.h"

using namespace std;

int main() {
    ListSeniman LS;
    ListPameran LP;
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