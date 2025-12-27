#ifndef FILM_H
#define FILM_H

#include <iostream>
#include <string>
using namespace std;

struct elmAktor {
    int id;
    string nama;
    char gender;        // 'L' = Aktor, 'P' = Aktris
    elmAktor *next;
};

struct elmFilm {
    int id;
    string judul;
    int tahun;
    elmFilm *next;
};

struct elmRelasi {
    elmAktor *aktor;
    elmFilm *film;
    elmRelasi *next;
};

struct ListAktor {
    elmAktor *first;
};

struct ListFilm {
    elmFilm *first;
};

struct ListRelasi {
    elmRelasi *first;
};

void createList(ListAktor &LA, ListFilm &LF, ListRelasi &LR);

// insert
void InsertFAktor(ListAktor &LA,int id, string nama, char gender);
void InsertLAktor(ListAktor &LA,int id, string nama, char gender);
void InsertFFilm(ListFilm &LF,int id, string judul, int tahun);
void InsertLFilm(ListFilm &LF,int id, string judul, int tahun);

// relasi
void RelasiAktorFilm(ListAktor &LA, ListFilm &LF, ListRelasi &LR,int idAktor, int idFilm);

// delete
void DeleteFAktor(ListAktor &LA, ListRelasi &LR);
void DeleteLAktor(ListAktor &LA, ListRelasi &LR);
void DeleteAktor(ListAktor &LA, ListRelasi &LR, int idAktor);

void DeleteFFilm(ListFilm &LF, ListRelasi &LR);
void DeleteLFilm(ListFilm &LF, ListRelasi &LR);
void DeleteFilm(ListFilm &LF, ListRelasi &LR, int idFilm);

// show
void showAll(ListAktor LA, ListFilm LF, ListRelasi LR);
void showFilmByAktor(ListAktor LA, ListRelasi LR, int idAktor);
void showAktorByFilm(ListFilm LF, ListRelasi LR, int idFilm);
void showTopAktor(ListAktor LA, ListRelasi LR);

//function bantuan 
bool isIDAdaFilm(ListFilm L, int idFilm);
bool isIDAdaAktor(ListAktor L, int idAktor);
#endif
