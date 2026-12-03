#include "mll.h"

// =========================================================================
// HELPER FORMATTER
// =========================================================================

// I.S. : nominal berupa bilangan bulat (Rupiah) terdefinisi.
// F.S. : Mengembalikan string berformat "Rp x.xxx.xxx".
string formatRupiah(long long nominal) {
    bool negatif = false;
    if (nominal < 0) {
        negatif = true;
        nominal = -nominal;
    }
    string angka = to_string(nominal);
    string hasil = "";
    int hitung = 0;
    int i = (int)angka.length() - 1;
    while (i >= 0) {
        if (hitung == 3) {
            hasil = "." + hasil;
            hitung = 0;
        }
        hasil = angka[i] + hasil;
        hitung++;
        i--;
    }
    if (negatif) {
        return "-Rp " + hasil;
    }
    return "Rp " + hasil;
}

// =========================================================================
// CREATE LIST
// =========================================================================

// I.S. : ListSeniman LS belum terinisialisasi.
// F.S. : Terbentuk DLL ListSeniman kosong (first = nullptr, last = nullptr).
void createListSeniman(ListSeniman &LS) {
    LS.first = nullptr;
    LS.last = nullptr;
}

// I.S. : ListPameran LP belum terinisialisasi.
// F.S. : Terbentuk SLL ListPameran kosong (first = nullptr).
void createListPameran(ListPameran &LP) {
    LP.first = nullptr;
}

// =========================================================================
// ALOKASI ELEMEN
// =========================================================================

// I.S. : Data seniman x terdefinisi.
// F.S. : Mengembalikan alamat node ElmSeniman baru dengan firstRelasi, next, prev = nullptr.
adrSeniman allocateSeniman(InfotypeSeniman x) {
    adrSeniman S = new ElmSeniman;
    S->info = x;
    S->firstRelasi = nullptr;
    S->next = nullptr;
    S->prev = nullptr;
    return S;
}

// I.S. : Data pameran x terdefinisi.
// F.S. : Mengembalikan alamat node ElmPameran baru dengan next = nullptr.
adrPameran allocatePameran(InfotypePameran x) {
    adrPameran P = new ElmPameran;
    P->info = x;
    P->next = nullptr;
    return P;
}

// I.S. : Atribut karya (idKarya, judulKarya, harga, statusTerjual) dan pointer P terdefinisi.
// F.S. : Mengembalikan alamat node ElmRelasi baru yang menunjuk ke Pameran P.
adrRelasi allocateRelasi(string idKarya, string judulKarya, long long harga,
                         bool statusTerjual, adrPameran P) {
    adrRelasi R = new ElmRelasi;
    R->idKarya = idKarya;
    R->judulKarya = judulKarya;
    R->harga = harga;
    R->statusTerjual = statusTerjual;
    R->pameran = P;
    R->next = nullptr;
    return R;
}

// =========================================================================
// INSERT ELEMEN
// =========================================================================

// I.S. : LS (DLL) mungkin kosong; S adalah elemen Seniman baru.
// F.S. : Elemen S disisipkan di akhir ListSeniman (Insert Last DLL).
void insertLastSeniman(ListSeniman &LS, adrSeniman S) {
    if (LS.first == nullptr) {
        LS.first = S;
        LS.last = S;
    } else {
        S->prev = LS.last;
        LS.last->next = S;
        LS.last = S;
    }
}

// I.S. : LP (SLL) mungkin kosong; P adalah elemen Pameran baru.
// F.S. : Elemen P disisipkan di awal ListPameran (Insert First SLL).
void insertFirstPameran(ListPameran &LP, adrPameran P) {
    P->next = LP.first;
    LP.first = P;
}

// I.S. : Elemen Seniman S terdefinisi; R adalah elemen Relasi karya baru.
// F.S. : Elemen R disisipkan di akhir rantai firstRelasi milik S (Insert Last).
void insertLastRelasi(adrSeniman S, adrRelasi R) {
    if (S != nullptr) {
        if (S->firstRelasi == nullptr) {
            S->firstRelasi = R;
        } else {
            adrRelasi Q = S->firstRelasi;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = R;
        }
    }
}

// =========================================================================
// SEARCH & CEK RELASI
// =========================================================================

// I.S. : LS dan idSeniman terdefinisi.
// F.S. : Mengembalikan alamat ElmSeniman jika ditemukan, atau nullptr.
adrSeniman searchSeniman(ListSeniman LS, string idSeniman) {
    adrSeniman P = LS.first;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.idSeniman == idSeniman) {
            found = true;
        } else {
            P = P->next;
        }
    }
    return P;
}

// I.S. : LP dan kodePameran terdefinisi.
// F.S. : Mengembalikan alamat ElmPameran jika ditemukan, atau nullptr.
adrPameran searchPameran(ListPameran LP, string kodePameran) {
    adrPameran P = LP.first;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->info.kodePameran == kodePameran) {
            found = true;
        } else {
            P = P->next;
        }
    }
    return P;
}

// I.S. : LS, idSeniman, dan kodePameran terdefinisi.
// F.S. : Mengembalikan true jika Seniman memiliki minimal 1 karya di Pameran tersebut.
bool isBerelasi(ListSeniman LS, string idSeniman, string kodePameran) {
    adrSeniman S = searchSeniman(LS, idSeniman);
    bool ketemu = false;
    if (S != nullptr) {
        adrRelasi R = S->firstRelasi;
        while (R != nullptr && !ketemu) {
            if (R->pameran != nullptr && R->pameran->info.kodePameran == kodePameran) {
                ketemu = true;
            } else {
                R = R->next;
            }
        }
    }
    return ketemu;
}

// I.S. : LS dan idKarya terdefinisi.
// F.S. : Jika karya ditemukan, found = true, owner menunjuk Seniman pemilik,
//        dan karya menunjuk ElmRelasi; jika tidak, found = false.
void findKaryaGlobal(ListSeniman LS, string idKarya, adrSeniman &owner,
                     adrRelasi &karya, bool &found) {
    owner = nullptr;
    karya = nullptr;
    found = false;

    adrSeniman S = LS.first;
    while (S != nullptr && !found) {
        adrRelasi R = S->firstRelasi;
        while (R != nullptr && !found) {
            if (R->idKarya == idKarya) {
                owner = S;
                karya = R;
                found = true;
            } else {
                R = R->next;
            }
        }
        if (!found) {
            S = S->next;
        }
    }
}

// =========================================================================
// DELETE ELEMEN
// =========================================================================

// I.S. : Elemen Seniman S dan idKarya terdefinisi.
// F.S. : Jika karya dengan idKarya ditemukan di S->firstRelasi, node dilepas
//        dan alamatnya disimpan di R; jika tidak ditemukan, R = nullptr.
void deleteRelasi(adrSeniman S, string idKarya, adrRelasi &R) {
    R = nullptr;
    if (S != nullptr) {
        adrRelasi curr = S->firstRelasi;
        adrRelasi prev = nullptr;
        bool found = false;

        while (curr != nullptr && !found) {
            if (curr->idKarya == idKarya) {
                found = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (found) {
            R = curr;
            if (prev == nullptr) {
                S->firstRelasi = curr->next;
            } else {
                prev->next = curr->next;
            }
            R->next = nullptr;
        }
    }
}

// I.S. : LS (DLL) dan idSeniman terdefinisi.
// F.S. : Jika Seniman ditemukan, seluruh relasi karyanya dihapus terlebih dahulu,
//        lalu node Seniman dilepas dari DLL (menjaga first, last, prev, next) dan sukses = true.
void deleteSeniman(ListSeniman &LS, string idSeniman, bool &sukses) {
    sukses = false;
    adrSeniman curr = searchSeniman(LS, idSeniman);

    if (curr != nullptr) {
        adrRelasi R = curr->firstRelasi;
        while (R != nullptr) {
            adrRelasi hapusR = R;
            R = R->next;
            delete hapusR;
        }
        curr->firstRelasi = nullptr;

        if (curr == LS.first && curr == LS.last) {
            LS.first = nullptr;
            LS.last = nullptr;
        } else if (curr == LS.first) {
            LS.first = curr->next;
            LS.first->prev = nullptr;
        } else if (curr == LS.last) {
            LS.last = curr->prev;
            LS.last->next = nullptr;
        } else {
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;
        }

        delete curr;
        sukses = true;
    }
}

// I.S. : LS (DLL), LP (SLL), dan kodePameran terdefinisi.
// F.S. : Jika Pameran ditemukan, seluruh relasi karya di semua seniman yang menunjuk
//        pameran tersebut dihapus dulu, lalu node Pameran dihapus dari SLL LP (sukses = true).
void deletePameran(ListSeniman &LS, ListPameran &LP, string kodePameran, bool &sukses) {
    sukses = false;
    adrPameran currP = LP.first;
    adrPameran prevP = nullptr;
    bool found = false;

    while (currP != nullptr && !found) {
        if (currP->info.kodePameran == kodePameran) {
            found = true;
        } else {
            prevP = currP;
            currP = currP->next;
        }
    }

    if (found) {
        adrSeniman S = LS.first;
        while (S != nullptr) {
            adrRelasi currR = S->firstRelasi;
            adrRelasi prevR = nullptr;
            while (currR != nullptr) {
                if (currR->pameran == currP) {
                    adrRelasi hapusR = currR;
                    if (prevR == nullptr) {
                        S->firstRelasi = currR->next;
                    } else {
                        prevR->next = currR->next;
                    }
                    currR = currR->next;
                    delete hapusR;
                } else {
                    prevR = currR;
                    currR = currR->next;
                }
            }
            S = S->next;
        }

        if (prevP == nullptr) {
            LP.first = currP->next;
        } else {
            prevP->next = currP->next;
        }
        delete currP;
        sukses = true;
    }
}

// =========================================================================
// HITUNG & TAMPILKAN
// =========================================================================

// I.S. : Alamat Seniman S terdefinisi.
// F.S. : Mengembalikan jumlah karya milik Seniman S.
int countKaryaBySeniman(adrSeniman S) {
    int jumlah = 0;
    if (S != nullptr) {
        adrRelasi R = S->firstRelasi;
        while (R != nullptr) {
            jumlah++;
            R = R->next;
        }
    }
    return jumlah;
}

// I.S. : LS dan alamat Pameran P terdefinisi.
// F.S. : Mengembalikan jumlah seluruh karya (tersedia & terjual) pada Pameran P.
int countKaryaByPameran(ListSeniman LS, adrPameran P) {
    int jumlah = 0;
    if (P != nullptr) {
        adrSeniman S = LS.first;
        while (S != nullptr) {
            adrRelasi R = S->firstRelasi;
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

// I.S. : LS terdefinisi.
// F.S. : Menampilkan seluruh Seniman (Parent) beserta karya dan Pameran (Child) terkait.
void showAllSenimanDenganPameran(ListSeniman LS) {
    cout << "\n=====================================================================" << endl;
    cout << "           DAFTAR SENIMAN & KARYA PAMERAN (PARENT -> CHILD)          " << endl;
    cout << "=====================================================================" << endl;
    if (LS.first == nullptr) {
        cout << "  (Belum ada data seniman)" << endl;
    } else {
        adrSeniman S = LS.first;
        while (S != nullptr) {
            cout << "[" << S->info.idSeniman << "] " << S->info.nama
                 << " | Aliran: " << S->info.aliranSeni
                 << " | Asal: " << S->info.kotaAsal
                 << " | Total Karya: " << countKaryaBySeniman(S) << endl;

            adrRelasi R = S->firstRelasi;
            if (R == nullptr) {
                cout << "    -> (Belum mendaftarkan karya)" << endl;
            } else {
                while (R != nullptr) {
                    string kodePam = (R->pameran != nullptr) ? R->pameran->info.kodePameran : "-";
                    string temaPam = (R->pameran != nullptr) ? R->pameran->info.tema : "-";
                    string status = R->statusTerjual ? "TERJUAL" : "Tersedia";
                    cout << "    -> [" << R->idKarya << "] " << R->judulKarya
                         << " | " << formatRupiah(R->harga)
                         << " | Pameran: " << kodePam << " (" << temaPam << ")"
                         << " | Status: " << status << endl;
                    R = R->next;
                }
            }
            S = S->next;
        }
    }
    cout << "=====================================================================" << endl;
}

// I.S. : LS dan LP terdefinisi.
// F.S. : Menampilkan seluruh Pameran (Child) beserta karya dan Seniman (Parent) terkait.
void showAllPameranDenganSeniman(ListSeniman LS, ListPameran LP) {
    cout << "\n=====================================================================" << endl;
    cout << "           DAFTAR PAMERAN & SENIMAN PESERTA (CHILD -> PARENT)        " << endl;
    cout << "=====================================================================" << endl;
    if (LP.first == nullptr) {
        cout << "  (Belum ada data pameran)" << endl;
    } else {
        adrPameran P = LP.first;
        while (P != nullptr) {
            int terisi = countKaryaByPameran(LS, P);
            cout << "[" << P->info.kodePameran << "] " << P->info.tema
                 << " | Jadwal: " << P->info.tglMulai << " s/d " << P->info.tglSelesai
                 << " | Kapasitas: " << terisi << "/" << P->info.kapasitasKarya << endl;

            int tampil = 0;
            adrSeniman S = LS.first;
            while (S != nullptr) {
                adrRelasi R = S->firstRelasi;
                while (R != nullptr) {
                    if (R->pameran == P) {
                        string status = R->statusTerjual ? "TERJUAL" : "Tersedia";
                        cout << "    -> [" << R->idKarya << "] " << R->judulKarya
                             << " | Seniman: " << S->info.nama << " (" << S->info.idSeniman << ")"
                             << " | " << formatRupiah(R->harga)
                             << " | " << status << endl;
                        tampil++;
                    }
                    R = R->next;
                }
                S = S->next;
            }
            if (tampil == 0) {
                cout << "    -> (Belum ada karya terdaftar di pameran ini)" << endl;
            }
            P = P->next;
        }
    }
    cout << "=====================================================================" << endl;
}

// =========================================================================
// BERSIHKAN MEMORI
// =========================================================================

// I.S. : LS dan LP terdefinisi.
// F.S. : Seluruh node relasi, seniman, dan pameran didealokasi hingga list kosong.
void destroyAllMLL(ListSeniman &LS, ListPameran &LP) {
    adrSeniman S = LS.first;
    while (S != nullptr) {
        adrRelasi R = S->firstRelasi;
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
    LS.last = nullptr;

    adrPameran P = LP.first;
    while (P != nullptr) {
        adrPameran hapusP = P;
        P = P->next;
        delete hapusP;
    }
    LP.first = nullptr;
}