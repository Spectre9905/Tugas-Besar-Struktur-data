#include <iostream>
#include "film.h"
#include "film.cpp"
using namespace std;

int main() {
    ListAktor LA;
    ListFilm LF;
    ListRelasi LR;

    createList(LA, LF, LR);

    InsertFAktor(LA, 1, "LeonardoDiCaprio", 'L');
    InsertLAktor(LA, 2, "KateWinslet", 'P');
    InsertFAktor(LA, 3, "BradPitt", 'L');
    InsertFFilm(LF, 1, "Interstellar", 2014);
    InsertLFilm(LF, 2, "Inception", 2010);
    InsertLFilm(LF, 3, "Titanic", 1997);
    RelasiAktorFilm(LA, LF, LR, 1, 2); // LeonardoDiCaprio - Inception
    RelasiAktorFilm(LA, LF, LR, 1, 3); // LeonardoDiCaprio - Titanic
    RelasiAktorFilm(LA, LF, LR, 2, 3); // KateWinslet - Titanic
    RelasiAktorFilm(LA, LF, LR, 3, 1); // BradPitt - Interstellar
    int pilih;
    do {
        cout << "\n===== MENU DATA PERFILMAN =====\n";
        cout << "1. Insert Aktor (Depan)\n";
        cout << "2. Insert Aktor (Belakang)\n";
        cout << "3. Insert Film (Depan)\n";
        cout << "4. Insert Film (Belakang)\n";
        cout << "5. Tampilkan Semua Film & Aktor\n";
        cout << "6. Hubungkan Aktor dengan Film\n";
        cout << "7. Tampilkan Film oleh Aktor\n";
        cout << "8. Tampilkan Aktor oleh Film\n";
        cout << "9. Hapus Aktor\n";
        cout << "10. Hapus Film\n";
        cout << "11. Tampilkan Aktor & Aktris Top\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilih;

        if (pilih == 1) {
            int id; string nama; char gender;
            cout << "ID Aktor   : "; cin >> id;
            cout << "Nama       : "; cin >> nama;
            cout << "Gender (L/P): "; cin >> gender;
            InsertFAktor(LA, id, nama, gender);
        }
        else if (pilih == 2) {
            int id; string nama; char gender;
            cout << "ID Aktor   : "; cin >> id;
            cout << "Nama       : "; cin >> nama;
            cout << "Gender (L/P): "; cin >> gender;
            InsertLAktor(LA, id, nama, gender);
        }
        else if (pilih == 3) {
            int id, tahun; string judul;
            cout << "ID Film : "; cin >> id;
            cout << "Judul   : "; cin >> judul;
            cout << "Tahun   : "; cin >> tahun;
            InsertFFilm(LF, id, judul, tahun);
        }
        else if (pilih == 4) {
            int id, tahun; string judul;
            cout << "ID Film : "; cin >> id;
            cout << "Judul   : "; cin >> judul;
            cout << "Tahun   : "; cin >> tahun;
            InsertLFilm(LF, id, judul, tahun);
        }
        else if (pilih == 5) {
            showAll(LA, LF, LR);
        }
        else if (pilih == 6) {
            int idAktor, idFilm;
            cout << "ID Aktor : "; cin >> idAktor;
            cout << "ID Film  : "; cin >> idFilm;
            RelasiAktorFilm(LA, LF, LR, idAktor, idFilm);
        }
        else if (pilih == 7) {
            int idAktor;
            cout << "ID Aktor: ";
            cin >> idAktor;
            showFilmByAktor(LA, LR, idAktor);
        }
        else if (pilih == 8) {
            int idFilm;
            cout << "ID Film: ";
            cin >> idFilm;
            showAktorByFilm(LF, LR, idFilm);
        }
        else if (pilih == 9) {
            int id;
            cout << "ID Aktor yang dihapus: ";
            cin >> id;
            DeleteAktor(LA, LR, id);
        }
        else if (pilih == 10) {
            int id;
            cout << "ID Film yang dihapus: ";
            cin >> id;
            DeleteFilm(LF, LR, id);
        }
        else if (pilih == 11) {
            showTopAktor(LA, LR);
        }

    } while (pilih != 0);

    cout << "Program selesai.\n";
    return 0;
}