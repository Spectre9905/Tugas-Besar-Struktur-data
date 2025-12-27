#include "film.h"

void createList(ListAktor &LA, ListFilm &LF, ListRelasi &LR) {
    LA.first = nullptr;
    LF.first = nullptr;
    LR.first = nullptr;
}
//insert
void InsertFAktor(ListAktor &LA, int id, string nama, char gender) {
    if (isIDAdaAktor(LA, id)) { //cek apakah id sudah ada
        cout << "Aktor dengan ID " << id << " sudah ada." << endl;
        return;
    }
    elmAktor *A = new elmAktor{id, nama, gender, LA.first};
    LA.first = A;
}

void InsertLAktor(ListAktor &LA, int id, string nama, char gender) {

    if (isIDAdaAktor(LA, id)) { //cek apakah id sudah ada
        cout << "Aktor dengan ID " << id << " sudah ada." << endl;
        return;
    }
    elmAktor *A = new elmAktor{id, nama, gender, nullptr}; //buat elm/node aktor baru
    if (LA.first == nullptr) { //kalau list masih kosong
        LA.first = A;
    } else {
        elmAktor *P = LA.first;
        while (P->next != nullptr) //loop sampai belakang
            P = P->next;
        P->next = A;
    }
}

void InsertFFilm(ListFilm &LF, int id, string judul, int tahun) {
    if (isIDAdaFilm(LF, id)) { //cek apakah id sudah ada
        cout << "Film dengan ID " << id << " sudah ada." << endl;
        return;
    }
    elmFilm *F = new elmFilm{id, judul, tahun, LF.first};
    LF.first = F;
}

void InsertLFilm(ListFilm &LF, int id, string judul, int tahun) {
    if (isIDAdaFilm(LF, id)) { //cek apakah id sudah ada
        cout << "Film dengan ID " << id << " sudah ada." << endl;
        return;
    }
    elmFilm *F = new elmFilm{id, judul, tahun, nullptr};

    if (LF.first == nullptr) {
        LF.first = F;
    } else {
        elmFilm *P = LF.first;
        while (P->next != nullptr)
            P = P->next;
        P->next = F;
    }
}

//relasi
void RelasiAktorFilm(ListAktor &LA, ListFilm &LF, ListRelasi &LR, int idAktor, int idFilm) {
    elmAktor *aktor = LA.first;
    elmFilm *film = LF.first;

    while(aktor != nullptr && aktor -> id != idAktor){
        aktor = aktor ->next;
    }

    while(film != nullptr && film -> id != idFilm){
        film = film ->next;
    }

  if (aktor != nullptr && film != nullptr) {

        // cek apakah relasi sudah ada
        elmRelasi *cek = LR.first;
        while (cek != nullptr) {
            if (cek->aktor == aktor && cek->film == film) {
                cout << "Relasi aktor dan film sudah ada" << endl;
                return; // keluar dari fungsi
            }
            cek = cek->next;
        }

        // Jika belum ada, buat relasi baru
        elmRelasi *rel = new elmRelasi;
        rel->aktor = aktor;
        rel->film = film;
        rel->next = LR.first;
        LR.first = rel;

    cout << "Relasi berhasil ditambahkan" << endl;

    } else {
    cout << "Aktor atau Film tidak ditemukan" << endl;
      
    }
}
//delete
void DeleteFAktor(ListAktor &LA, ListRelasi &LR) {
    if (LA.first != nullptr) {
        elmAktor *A = LA.first;
        LA.first = A->next;

        // hapus relasi
        elmRelasi *R = LR.first, *Q = nullptr;
        while (R != nullptr) {
            if (R->aktor == A) {
                if (Q == nullptr) LR.first = R->next;
                else Q->next = R->next;
                elmRelasi *del = R;
                R = R->next;
                delete del;
            } else {
                Q = R;
                R = R->next;
            }
        }
        delete A;
    }
}

void DeleteLAktor(ListAktor &LA, ListRelasi &LR) {
    if (LA.first != nullptr) {
        elmAktor *P = LA.first, *Q = nullptr;
        while (P->next != nullptr) {
            Q = P;
            P = P->next;
        }

        // hapus relasi
        elmRelasi *R = LR.first, *S = nullptr;
        while (R != nullptr) {
            if (R->aktor == P) {
                if (S == nullptr) LR.first = R->next;
                else S->next = R->next;
                elmRelasi *del = R;
                R = R->next;
                delete del;
            } else {
                S = R;
                R = R->next;
            }
        }

        if (Q == nullptr) LA.first = nullptr;
        else Q->next = nullptr;

        delete P;
    }
}

void DeleteAktor(ListAktor &LA, ListRelasi &LR, int idAktor) {
    elmAktor *P = LA.first, *Q = nullptr;
    while (P != nullptr && P->id != idAktor) {
        Q = P;
        P = P->next;
    }

    if (P != nullptr) {
        // hapus relasi
        elmRelasi *R = LR.first, *S = nullptr;
        while (R != nullptr) {
            if (R->aktor == P) {
                if (S == nullptr) LR.first = R->next;
                else S->next = R->next;
                elmRelasi *del = R;
                R = R->next;
                delete del;
            } else {
                S = R;
                R = R->next;
            }
        }

        if (Q == nullptr) LA.first = P->next;
        else Q->next = P->next;
        delete P;
    }
}

void DeleteFFilm(ListFilm &LF, ListRelasi &LR) {
    if (LF.first != nullptr) {
        elmFilm *F = LF.first;
        LF.first = F->next;

        elmRelasi *R = LR.first, *Q = nullptr;
        while (R != nullptr) {
            if (R->film == F) {
                if (Q == nullptr) LR.first = R->next;
                else Q->next = R->next;
                elmRelasi *del = R;
                R = R->next;
                delete del;
            } else {
                Q = R;
                R = R->next;
            }
        }
        delete F;
    }
}

void DeleteLFilm(ListFilm &LF, ListRelasi &LR) {
    if (LF.first != nullptr) {
        elmFilm *P = LF.first, *Q = nullptr;
        while (P->next != nullptr) {
            Q = P;
            P = P->next;
        }

        elmRelasi *R = LR.first, *S = nullptr;
        while (R != nullptr) {
            if (R->film == P) {
                if (S == nullptr) LR.first = R->next;
                else S->next = R->next;
                elmRelasi *del = R;
                R = R->next;
                delete del;
            } else {
                S = R;
                R = R->next;
            }
        }

        if (Q == nullptr) LF.first = nullptr;
        else Q->next = nullptr;
        delete P;
    }
}

void DeleteFilm(ListFilm &LF, ListRelasi &LR, int idFilm) {
    elmFilm *P = LF.first, *Q = nullptr;
    while (P != nullptr && P->id != idFilm) {
        Q = P;
        P = P->next;
    }

    if (P != nullptr) {
        elmRelasi *R = LR.first, *S = nullptr;
        while (R != nullptr) {
            if (R->film == P) {
                if (S == nullptr) LR.first = R->next;
                else S->next = R->next;
                elmRelasi *del = R;
                R = R->next;
                delete del;
            } else {
                S = R;
                R = R->next;
            }
        }

        if (Q == nullptr) LF.first = P->next;
        else Q->next = P->next;
        delete P;
    }
}

//show
void showAll(ListAktor LA, ListFilm LF, ListRelasi LR){
  elmFilm *f = LF.first;

  while(f != nullptr){
     cout << "Film : " << f->judul << " (" << f->tahun << ")" << f->id << " \n";
        cout << "Aktor/Aktris : \n";

  elmRelasi *r = LR.first;
    while( r != nullptr){
      if (r->film == f){
        cout << "-" << r->aktor->nama <<endl;
      }
      r= r->next;
    }
    cout << " \n" << endl;
    f = f-> next;
  }
}
void showFilmByAktor(ListAktor LA, ListRelasi LR, int idAktor){
    elmRelasi *r = LR.first;
    bool found = false;

    cout << "Film yang dibintangi aktor ID " << idAktor << ":\n";

    while (r != nullptr) {
        if (r->aktor->id == idAktor) {
            cout << " - " << r->film->judul << endl;
            found = true;
        }
        r = r->next;
    }

    if (!found) {
        cout << "Tidak ada film.\n";
    }
}

void showAktorByFilm(ListFilm LF, ListRelasi LR, int idFilm){
  elmRelasi *r = LR.first;
    bool found = false;

    cout << "Aktor/Aktris pada film ID " << idFilm << ":\n";

    while (r != nullptr) {
        if (r->film->id == idFilm) {
            cout << " - " << r->aktor->nama << endl;
            found = true;
        }
        r = r->next;
    }

    if (!found) {
        cout << "Tidak ada aktor/aktris.\n";
    }
}


void showTopAktor(ListAktor LA, ListRelasi LR) {
    elmAktor *A;
    elmRelasi *R;

    int maxAktor = 0;
    int maxAktris = 0;

    //cari nilai max(aktor/aktris dengan film terbanyak)
    A = LA.first;
    while (A != nullptr) {
        int count = 0;
        R = LR.first;
        while (R != nullptr) {
            if (R->aktor == A) {
                count++;
            }
            R = R->next;
        }

        if (A->gender == 'L' && count > maxAktor) {
            maxAktor = count;
        }
        if (A->gender == 'P' && count > maxAktris) {
            maxAktris = count;
        }
        A = A->next;
    }

    //tampilkan aktor top
    cout << "Aktor Top (" << maxAktor << " film):" << endl;
    A = LA.first;
    while (A != nullptr) {
        int count = 0;
        R = LR.first;
        while (R != nullptr) {
            if (R->aktor == A) {
                count++;
            }
            R = R->next;
        }

        if (A->gender == 'L' && count == maxAktor && maxAktor > 0) {
            cout << "- " << A->nama << " (Aktor)" << endl;
        }
        A = A->next;
    }

    cout << endl;

    //tampilkan aktris top
    cout << "Aktris Top (" << maxAktris << " film):" << endl;
    A = LA.first;
    while (A != nullptr) {
        int count = 0;
        R = LR.first;
        while (R != nullptr) {
            if (R->aktor == A) {
                count++;
            }
            R = R->next;
        }

        if (A->gender == 'P' && count == maxAktris && maxAktris > 0) {
            cout << "- " << A->nama << " (Aktris)" << endl;
        }
        A = A->next;
    }
}

bool isIDAdaFilm(ListFilm L, int idFilm) {
    elmFilm *p = L.first;
    while (p != nullptr) {
        if (p->id == idFilm) {
            return true;
        }
        p = p->next;
    }
    return false;
}

bool isIDAdaAktor(ListAktor L, int idAktor) {
    elmAktor *p = L.first;
    while (p != nullptr) {
        if (p->id == idAktor) {
            return true;
        }
        p = p->next;
    }
    return false;
}
