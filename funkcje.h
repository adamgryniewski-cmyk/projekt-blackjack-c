#ifndef FUNKCJE_H
#define FUNKCJE_H

int losuj();

typedef struct Gracz {
    char nick[50];
    int rok;
    int kasa;
    struct Gracz *next;
} Gracz;

void dodaj(Gracz **glowa);
void usun(Gracz **glowa);
void edytuj(Gracz *glowa);
void wypisz(Gracz *glowa);
void szukaj(Gracz *glowa);
void sortujNick(Gracz *glowa);
void sortujKasa(Gracz *glowa);
void zapisz(Gracz *glowa, char *nazwa);
void wczytaj(Gracz **glowa, char *nazwa);
void graj(Gracz *glowa);
void czysc(Gracz **glowa);
void ranking(Gracz *glowa);
void pozyczka(Gracz *glowa);

#endif