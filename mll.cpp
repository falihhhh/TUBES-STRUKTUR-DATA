#include "mll.h"

// I.S. : Terdefinisi bilangan bulat nominal (Rupiah).
// F.S. : Mengembalikan string terformat dengan pemisah ribuan titik.
string formatRupiah(long long nominal) {
    bool negatif = false;
    long long nilai = nominal;
    if (nilai < 0) {
        negatif = true;
        nilai = -nilai;
    }
    string digits = to_string(nilai);
    string hasil = "";
    int hitung = 0;
    int i = static_cast<int>(digits.length()) - 1;
    while (i >= 0) {
        if (hitung > 0 && hitung % 3 == 0) {
            hasil = "." + hasil;
        }
        hasil = digits[i] + hasil;
        hitung++;
        i--;
    }
    if (negatif) {
        return "-Rp " + hasil;
    }
    return "Rp " + hasil;
}

// ==========================================================
// OPERASI PRIMITIF LIST SENIMAN (PARENT)
// ==========================================================

// I.S. : ListSeniman LS belum terinisialisasi.
// F.S. : Terbentuk ListSeniman kosong (LS.first = nullptr).
void createListSeniman(ListSeniman &LS) {
    LS.first = nullptr;
}

// I.S. : Terdefinisi data seniman x.
// F.S. : Mengembalikan alamat elemen Seniman baru dengan list relasi kosong dan next = nullptr.
adrSeniman allocateSeniman(InfotypeSeniman x) {
    adrSeniman S = new ElmSeniman;
    S->info = x;
    createListRelasi(S->relasi);
    S->next = nullptr;
    return S;
}

// I.S. : ListSeniman LS mungkin kosong; S adalah elemen seniman baru.
// F.S. : Elemen S disisipkan di posisi terakhir ListSeniman LS.
void insertLastSeniman(ListSeniman &LS, adrSeniman S) {
    if (S != nullptr) {
        S->next = nullptr;
        if (LS.first == nullptr) {
            LS.first = S;
        } else {
            adrSeniman P = LS.first;
            while (P->next != nullptr) {
                P = P->next;
            }
            P->next = S;
        }
    }
}

// I.S. : ListSeniman LS mungkin kosong; idSeniman terdefinisi.
// F.S. : Mengembalikan alamat Seniman jika ditemukan, atau nullptr jika tidak ditemukan.
adrSeniman searchSeniman(ListSeniman LS, string idSeniman) {
    adrSeniman P = LS.first;
    adrSeniman hasil = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.idSeniman == idSeniman) {
            hasil = P;
            found = true;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

// I.S. : ListSeniman LS terdefinisi; idSeniman akan dilepas dari list.
// F.S. : Elemen Seniman dengan idSeniman dilepas dari LS dan alamatnya disimpan di S.
void removeSenimanNode(ListSeniman &LS, string idSeniman, adrSeniman &S) {
    S = nullptr;
    adrSeniman curr = LS.first;
    adrSeniman prev = nullptr;
    bool found = false;

    while (curr != nullptr && !found) {
        if (curr->info.idSeniman == idSeniman) {
            found = true;
            S = curr;
            if (prev == nullptr) {
                LS.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            S->next = nullptr;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

// ==========================================================
// OPERASI PRIMITIF LIST PAMERAN (CHILD)
// ==========================================================

// I.S. : ListPameran LP belum terinisialisasi.
// F.S. : Terbentuk ListPameran kosong (LP.first = nullptr).
void createListPameran(ListPameran &LP) {
    LP.first = nullptr;
}

// I.S. : Terdefinisi data pameran x.
// F.S. : Mengembalikan alamat elemen Pameran baru dengan next = nullptr.
adrPameran allocatePameran(InfotypePameran x) {
    adrPameran P = new ElmPameran;
    P->info = x;
    P->next = nullptr;
    return P;
}

// I.S. : ListPameran LP mungkin kosong; P adalah elemen pameran baru.
// F.S. : Elemen P disisipkan di posisi pertama ListPameran LP.
void insertFirstPameran(ListPameran &LP, adrPameran P) {
    if (P != nullptr) {
        P->next = LP.first;
        LP.first = P;
    }
}

// I.S. : ListPameran LP mungkin kosong; kodePameran terdefinisi.
// F.S. : Mengembalikan alamat Pameran jika ditemukan, atau nullptr jika tidak ditemukan.
adrPameran searchPameran(ListPameran LP, string kodePameran) {
    adrPameran P = LP.first;
    adrPameran hasil = nullptr;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.kodePameran == kodePameran) {
            hasil = P;
            found = true;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

// I.S. : ListPameran LP terdefinisi; kodePameran akan dilepas dari list.
// F.S. : Elemen Pameran dengan kodePameran dilepas dari LP dan alamatnya disimpan di P.
void removePameranNode(ListPameran &LP, string kodePameran, adrPameran &P) {
    P = nullptr;
    adrPameran curr = LP.first;
    adrPameran prev = nullptr;
    bool found = false;

    while (curr != nullptr && !found) {
        if (curr->info.kodePameran == kodePameran) {
            found = true;
            P = curr;
            if (prev == nullptr) {
                LP.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            P->next = nullptr;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

// ==========================================================
// OPERASI PRIMITIF LIST RELASI (KARYA SENI DI DALAM PARENT)
// ==========================================================

// I.S. : ListRelasi LR belum terinisialisasi.
// F.S. : Terbentuk ListRelasi kosong (LR.first = nullptr).
void createListRelasi(ListRelasi &LR) {
    LR.first = nullptr;
}

// I.S. : Terdefinisi data karya x dan alamat pameran P.
// F.S. : Mengembalikan alamat elemen Relasi baru menunjuk ke P dengan next = nullptr.
adrRelasi allocateRelasi(InfotypeRelasi x, adrPameran P) {
    adrRelasi R = new ElmRelasi;
    R->info = x;
    R->pameran = P;
    R->next = nullptr;
    return R;
}

// I.S. : ListRelasi LR mungkin kosong; R adalah elemen relasi baru.
// F.S. : Elemen R disisipkan di posisi terakhir ListRelasi LR.
void insertLastRelasi(ListRelasi &LR, adrRelasi R) {
    if (R != nullptr) {
        R->next = nullptr;
        if (LR.first == nullptr) {
            LR.first = R;
        } else {
            adrRelasi P = LR.first;
            while (P->next != nullptr) {
                P = P->next;
            }
            P->next = R;
        }
    }
}

// I.S. : ListRelasi LR mungkin kosong; idKarya terdefinisi.
// F.S. : Mengembalikan alamat elemen Relasi jika ditemukan, atau nullptr jika tidak ditemukan.
adrRelasi searchRelasiByID(ListRelasi LR, string idKarya) {
    adrRelasi R = LR.first;
    adrRelasi hasil = nullptr;
    bool found = false;
    while (R != nullptr && !found) {
        if (R->info.idKarya == idKarya) {
            hasil = R;
            found = true;
        } else {
            R = R->next;
        }
    }
    return hasil;
}

// I.S. : ListRelasi LR terdefinisi; idKarya yang akan dihapus terdefinisi.
// F.S. : Elemen relasi dengan idKarya dilepas dari LR dan alamatnya disimpan di R.
void deleteRelasi(ListRelasi &LR, string idKarya, adrRelasi &R) {
    R = nullptr;
    adrRelasi curr = LR.first;
    adrRelasi prev = nullptr;
    bool found = false;

    while (curr != nullptr && !found) {
        if (curr->info.idKarya == idKarya) {
            found = true;
            R = curr;
            if (prev == nullptr) {
                LR.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            R->next = nullptr;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

// ==========================================================
// OPERASI UMUM MLL
// ==========================================================

// I.S. : ListSeniman LS dan idKarya terdefinisi.
// F.S. : Jika karya ditemukan di salah satu seniman, owner dan karya berisi alamatnya (found = true).
void findKaryaGlobal(ListSeniman LS, string idKarya, adrSeniman &owner, adrRelasi &karya, bool &found) {
    owner = nullptr;
    karya = nullptr;
    found = false;
    adrSeniman S = LS.first;
    while (S != nullptr && !found) {
        adrRelasi R = searchRelasiByID(S->relasi, idKarya);
        if (R != nullptr) {
            owner = S;
            karya = R;
            found = true;
        } else {
            S = S->next;
        }
    }
}

// I.S. : ListSeniman LS, idSeniman, dan kodePameran terdefinisi.
// F.S. : Mengembalikan true jika seniman memiliki minimal satu karya di pameran tersebut, false jika tidak.
bool isBerelasi(ListSeniman LS, string idSeniman, string kodePameran) {
    adrSeniman S = searchSeniman(LS, idSeniman);
    bool berelasi = false;
    if (S != nullptr) {
        adrRelasi R = S->relasi.first;
        while (R != nullptr && !berelasi) {
            if (R->pameran != nullptr && R->pameran->info.kodePameran == kodePameran) {
                berelasi = true;
            } else {
                R = R->next;
            }
        }
    }
    return berelasi;
}

// I.S. : Terdefinisi alamat seniman S.
// F.S. : Mengembalikan jumlah karya (relasi) milik seniman S.
int countKaryaBySeniman(adrSeniman S) {
    int jumlah = 0;
    if (S != nullptr) {
        adrRelasi R = S->relasi.first;
        while (R != nullptr) {
            jumlah++;
            R = R->next;
        }
    }
    return jumlah;
}

// I.S. : ListSeniman LS dan alamat pameran P terdefinisi.
// F.S. : Mengembalikan total karya (relasi) yang terdaftar pada pameran P.
int countKaryaByPameran(ListSeniman LS, adrPameran P) {
    int jumlah = 0;
    if (P != nullptr) {
        adrSeniman S = LS.first;
        while (S != nullptr) {
            adrRelasi R = S->relasi.first;
            while (R != nullptr) {
                if (R->pameran == P) {
                    jumlah++;
                }
                R = R->next;
            }
            S = S->next;
        }
    }
    return jumlah;
}

// I.S. : ListSeniman LS terdefinisi.
// F.S. : Menampilkan seluruh Seniman (Parent) beserta daftar Pameran dan karyanya ke layar.
void showAllSenimanDenganPameran(ListSeniman LS) {
    cout << "\n==========================================================================" << endl;
    cout << "           DAFTAR SELURUH SENIMAN BESERTA KARYA & PAMERANNYA" << endl;
    cout << "==========================================================================" << endl;
    if (LS.first == nullptr) {
        cout << "  (Belum ada data seniman yang terdaftar.)" << endl;
    } else {
        adrSeniman S = LS.first;
        int no = 1;
        while (S != nullptr) {
            cout << no << ". [" << S->info.idSeniman << "] " << S->info.nama
                 << " | Aliran: " << S->info.aliranSeni
                 << " | Kota: " << S->info.kotaAsal
                 << " | Total Karya: " << countKaryaBySeniman(S) << endl;

            adrRelasi R = S->relasi.first;
            if (R == nullptr) {
                cout << "     -> Belum memiliki karya yang didaftarkan ke pameran." << endl;
            } else {
                while (R != nullptr) {
                    string statusStr = R->info.statusTerjual ? "TERJUAL" : "Tersedia";
                    string infoPameran = (R->pameran != nullptr)
                                         ? (R->pameran->info.kodePameran + " - " + R->pameran->info.tema)
                                         : "-";
                    cout << "     -> [" << R->info.idKarya << "] " << R->info.judulKarya
                         << " | " << formatRupiah(R->info.harga)
                         << " | Status: " << statusStr
                         << " | Pameran: " << infoPameran << endl;
                    R = R->next;
                }
            }
            S = S->next;
            no++;
        }
    }
    cout << "==========================================================================" << endl;
}

// I.S. : ListSeniman LS dan ListPameran LP terdefinisi.
// F.S. : Menampilkan seluruh Pameran (Child) beserta daftar Seniman dan karyanya ke layar.
void showAllPameranDenganSeniman(ListSeniman LS, ListPameran LP) {
    cout << "\n==========================================================================" << endl;
    cout << "           DAFTAR SELURUH PAMERAN BESERTA SENIMAN & KARYANYA" << endl;
    cout << "==========================================================================" << endl;
    if (LP.first == nullptr) {
        cout << "  (Belum ada data pameran yang terdaftar.)" << endl;
    } else {
        adrPameran P = LP.first;
        int no = 1;
        while (P != nullptr) {
            int terisi = countKaryaByPameran(LS, P);
            cout << no << ". [" << P->info.kodePameran << "] " << P->info.tema
                 << " (" << P->info.tglMulai << " s/d " << P->info.tglSelesai << ")"
                 << " | Kapasitas: " << terisi << "/" << P->info.kapasitasKarya << " karya" << endl;

            bool adaKarya = false;
            adrSeniman S = LS.first;
            while (S != nullptr) {
                adrRelasi R = S->relasi.first;
                while (R != nullptr) {
                    if (R->pameran == P) {
                        adaKarya = true;
                        string statusStr = R->info.statusTerjual ? "TERJUAL" : "Tersedia";
                        cout << "     -> [" << R->info.idKarya << "] " << R->info.judulKarya
                             << " | Seniman: " << S->info.nama << " (" << S->info.idSeniman << ")"
                             << " | " << formatRupiah(R->info.harga)
                             << " | Status: " << statusStr << endl;
                    }
                    R = R->next;
                }
                S = S->next;
            }
            if (!adaKarya) {
                cout << "     -> Belum ada karya yang terdaftar di pameran ini." << endl;
            }
            P = P->next;
            no++;
        }
    }
    cout << "==========================================================================" << endl;
}

// I.S. : ListSeniman LS dan ListPameran LP terdefinisi.
// F.S. : Seluruh memori elemen relasi, seniman, dan pameran didealokasi.
void destroyAllMLL(ListSeniman &LS, ListPameran &LP) {
    adrSeniman S = LS.first;
    while (S != nullptr) {
        adrRelasi R = S->relasi.first;
        while (R != nullptr) {
            adrRelasi hapusR = R;
            R = R->next;
            delete hapusR;
        }
        adrSeniman hapusS = S;
        S = S->next;
        delete hapusS;
    }
    LS.first = nullptr;

    adrPameran P = LP.first;
    while (P != nullptr) {
        adrPameran hapusP = P;
        P = P->next;
        delete hapusP;
    }
    LP.first = nullptr;
}