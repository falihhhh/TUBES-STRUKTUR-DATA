#include <iostream>
#include "mll.h"
using namespace std;

int main() {
    ListSeniman LS;
    ListPameran LP;
    createListSeniman(LS);
    createListPameran(LP);

    // Tes Insert Last Seniman (Parent)
    insertLastSeniman(LS, allocateSeniman({"SN-01", "Affandi", "Ekspresionisme", "Cirebon"}));
    insertLastSeniman(LS, allocateSeniman({"SN-02", "Raden Saleh", "Romantisme", "Semarang"}));

    // Tes Insert First Pameran (Child)
    insertFirstPameran(LP, allocatePameran({"PM-02", "Modernisme", "2026-11-20", "2026-12-05", 4}));
    insertFirstPameran(LP, allocatePameran({"PM-01", "Nusantara", "2026-11-01", "2026-11-15", 4}));

    // Tes Relasi M-N (Karya di dalam Parent)
    adrSeniman s1 = searchSeniman(LS, "SN-01");
    adrSeniman s2 = searchSeniman(LS, "SN-02");
    adrPameran p1 = searchPameran(LP, "PM-01");
    adrPameran p2 = searchPameran(LP, "PM-02");

    if (s1 != nullptr && p1 != nullptr) {
        insertLastRelasi(s1->relasi, allocateRelasi({"K01", "Matahari Pagi", 15000000, false}, p1));
    }
    if (s2 != nullptr && p2 != nullptr) {
        insertLastRelasi(s2->relasi, allocateRelasi({"K02", "Penangkapan Diponegoro", 25000000, false}, p2));
    }

    showAllSenimanDenganPameran(LS);
    showAllPameranDenganSeniman(LS, LP);

    // Tes cek relasi & pencarian karya global
    cout << "\n[Tes Relasi] SN-01 di PM-01 : "
         << (isBerelasi(LS, "SN-01", "PM-01") ? "Berelasi" : "Tidak Berelasi") << endl;

    adrSeniman owner = nullptr;
    adrRelasi karya = nullptr;
    bool found = false;
    findKaryaGlobal(LS, "K02", owner, karya, found);
    if (found) {
        cout << "[Tes Cari Karya] Ditemukan " << karya->info.judulKarya
             << " milik " << owner->info.nama
             << " (" << formatRupiah(karya->info.harga) << ")" << endl;
    }

    destroyAllMLL(LS, LP);
    return 0;
}