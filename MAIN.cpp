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
    adrPameran p1 = searchPameran(LP, "PM-01");
    if (s1 != nullptr && p1 != nullptr) {
        insertLastRelasi(s1->relasi, allocateRelasi({"K01", "Matahari Pagi", 15000000, false}, p1));
    }

    showAllSenimanDenganPameran(LS);
    showAllPameranDenganSeniman(LS, LP);

    destroyAllMLL(LS, LP);
    return 0;
}