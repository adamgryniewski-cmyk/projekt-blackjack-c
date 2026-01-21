#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "funkcje.h"

void flush() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void dodaj(Gracz **glowa) {
    Gracz *nowy = (Gracz*)malloc(sizeof(Gracz));
    if (nowy == NULL) {
        printf("Blad: Brak pamieci.\n");
        return;
    }

    printf("Nick: ");
    if (scanf("%49s", nowy->nick) != 1) {
        free(nowy);
        flush();
        return;
    }

    printf("Rok ur: ");
    if (scanf("%d", &nowy->rok) != 1) {
        free(nowy);
        flush();
        return;
    }
    
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    int obecnyRok = tm.tm_year + 1900;

    if (obecnyRok - nowy->rok < 18) {
        printf("Musisz miec 18 lat, zapraszamy pozniej.\n");
        free(nowy);
        return;
    }
    
    nowy->kasa = 100;
    nowy->next = *glowa;
    *glowa = nowy;
}

void usun(Gracz **glowa) {
    char cel[50];
    printf("Kogo usunac: ");
    if (scanf("%49s", cel) != 1) { flush(); return; }
    
    Gracz *curr = *glowa;
    Gracz *prev = NULL;
    
    while (curr != NULL) {
        if (strcmp(curr->nick, cel) == 0) {
            if (prev == NULL) *glowa = curr->next;
            else prev->next = curr->next;
            free(curr);
            printf("Gracz usuniety.\n");
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("Nie znaleziono gracza.\n");
}

void edytuj(Gracz *glowa) {
    char cel[50];
    printf("Kogo edytowac: ");
    if (scanf("%49s", cel) != 1) { flush(); return; }
    while (glowa != NULL) {
        if (strcmp(glowa->nick, cel) == 0) {
            printf("Nowa kasa: ");
            if (scanf("%d", &glowa->kasa) != 1) flush();
            return;
        }
        glowa = glowa->next;
    }
    printf("Nie znaleziono gracza.\n");
}

void wypisz(Gracz *glowa) {
    if (glowa == NULL) {
        printf("Baza jest pusta.\n");
        return;
    }
    printf("\n%-15s | %-5s | %-5s\n", "Nick", "Rok", "Kasa");
    while (glowa != NULL) {
        printf("%-15s | %-5d | %-5d\n", glowa->nick, glowa->rok, glowa->kasa);
        glowa = glowa->next;
    }
}

void szukaj(Gracz *glowa) {
    char cel[50];
    int znaleziono = 0;
    printf("Szukaj nicku: ");
    if (scanf("%49s", cel) != 1) { flush(); return; }
    while (glowa != NULL) {
        if (strstr(glowa->nick, cel) != NULL) {
            printf("Znaleziono: %s, Kasa: %d\n", glowa->nick, glowa->kasa);
            znaleziono = 1;
        }
        glowa = glowa->next;
    }
    if (!znaleziono) printf("Brak wynikow dla: %s\n", cel);
}

void sortujNick(Gracz *glowa) {
    int zamiana;
    Gracz *ptr1;
    if (glowa == NULL) return;
    do {
        zamiana = 0;
        ptr1 = glowa;
        while (ptr1->next != NULL) {
            if (strcmp(ptr1->nick, ptr1->next->nick) > 0) {
                int tempK = ptr1->kasa; ptr1->kasa = ptr1->next->kasa; ptr1->next->kasa = tempK;
                int tempR = ptr1->rok; ptr1->rok = ptr1->next->rok; ptr1->next->rok = tempR;
                char tempN[50]; strcpy(tempN, ptr1->nick); strcpy(ptr1->nick, ptr1->next->nick); strcpy(ptr1->next->nick, tempN);
                zamiana = 1;
            }
            ptr1 = ptr1->next;
        }
    } while (zamiana);
}

void sortujKasa(Gracz *glowa) {
    int zamiana;
    Gracz *ptr1;
    if (glowa == NULL) return;
    do {
        zamiana = 0;
        ptr1 = glowa;
        while (ptr1->next != NULL) {
            if (ptr1->kasa < ptr1->next->kasa) {
                int tempK = ptr1->kasa; ptr1->kasa = ptr1->next->kasa; ptr1->next->kasa = tempK;
                int tempR = ptr1->rok; ptr1->rok = ptr1->next->rok; ptr1->next->rok = tempR;
                char tempN[50]; strcpy(tempN, ptr1->nick); strcpy(ptr1->nick, ptr1->next->nick); strcpy(ptr1->next->nick, tempN);
                zamiana = 1;
            }
            ptr1 = ptr1->next;
        }
    } while (zamiana);
}

void zapisz(Gracz *glowa, char *nazwa) {
    FILE *f = fopen(nazwa, "w");
    if (!f) {
        printf("Blad: Nie udalo sie otworzyc pliku do zapisu.\n");
        return;
    }
    while (glowa != NULL) {
        fprintf(f, "%s %d %d\n", glowa->nick, glowa->rok, glowa->kasa);
        glowa = glowa->next;
    }
    fclose(f);
}

void czysc(Gracz **glowa) {
    Gracz *tmp;
    while (*glowa != NULL) {
        tmp = *glowa;
        *glowa = (*glowa)->next;
        free(tmp);
    }
}

void wczytaj(Gracz **glowa, char *nazwa) {
    czysc(glowa);
    FILE *f = fopen(nazwa, "r");
    if (!f) {
        printf("Informacja: Nie znaleziono pliku bazy. Zostanie utworzony nowy.\n");
        return;
    }
    char n[50]; int r, k;
    while (fscanf(f, "%49s %d %d", n, &r, &k) == 3) {
        Gracz *nowy = (Gracz*)malloc(sizeof(Gracz));
        if (nowy == NULL) break;
        strcpy(nowy->nick, n);
        nowy->rok = r;
        nowy->kasa = k;
        nowy->next = *glowa;
        *glowa = nowy;
    }
    fclose(f);
}

int losuj() {
    int f = rand() % 13;
    if (f <= 7) return f + 2;
    else if (f <= 11) return 10;
    else return 11;
}

void graj(Gracz *glowa) {
    char cel[50];
    printf("Kto gra (nick): ");
    if (scanf("%49s", cel) != 1) { flush(); return; }
    Gracz *g = glowa;
    while (g != NULL) {
        if (strcmp(g->nick, cel) == 0) break;
        g = g->next;
    }
    if (g == NULL) { printf("Nie ma takiego gracza.\n"); return; }

    int wybor = 0;
    while (wybor != 2) {
        printf("\nGrasz jako: %s | Saldo: %d\n", g->nick, g->kasa);
        printf("1. Rozdanie\n2. Wyjscie\nWybor: ");
        if (scanf("%d", &wybor) != 1) { flush(); continue; }

        if (wybor == 1) {
            int stawka;
            printf("Stawka: ");
            if (scanf("%d", &stawka) != 1) { flush(); continue; }
            if (stawka > g->kasa || stawka < 1) {
                printf("Bledna stawka.\n");
                continue;
            }

            int pG = losuj() + losuj();
            int pK = losuj();
            printf("Masz: %d | Krupier: %d\n", pG, pK);

            if (pG == 21) {
                printf("Blackjack!\n");
                g->kasa += (stawka * 3) / 2;
            } else {
                int dec = 1;
                while (pG < 21 && dec == 1) {
                    printf("1. Dobierz 2. Stop: ");
                    if (scanf("%d", &dec) != 1) { flush(); break; }
                    if (dec == 1) {
                        pG += losuj();
                        printf("Masz: %d\n", pG);
                    }
                }
                if (pG > 21) {
                    printf("Przegrana - przekroczyles 21.\n");
                    g->kasa -= stawka;
                } else {
                    while (pK < 17) pK += losuj();
                    printf("Krupier ma: %d\n", pK);
                    if (pK > 21 || pG > pK) {
                        printf("Wygrywasz!\n");
                        g->kasa += stawka;
                    } else if (pG < pK) {
                        printf("Przegrywasz.\n");
                        g->kasa -= stawka;
                    } else {
                        printf("Remis.\n");
                    }
                }
            }
        }
    }
}

void ranking(Gracz *glowa) {
    if (glowa == NULL) {
        printf("Brak graczy do rankingu.\n");
        return;
    }
    sortujKasa(glowa);
    printf("\n--- TOP 3 BOGACZY ---\n");
    int i = 1;
    while (glowa != NULL && i <= 3) {
        printf("%d. %s: %d$\n", i, glowa->nick, glowa->kasa);
        glowa = glowa->next;
        i++;
    }
}

void pozyczka(Gracz *glowa) {
    char cel[50];
    printf("Dla kogo reset: ");
    if (scanf("%49s", cel) != 1) { flush(); return; }
    while (glowa != NULL) {
        if (strcmp(glowa->nick, cel) == 0) {
            if (glowa->kasa <= 0) {
                glowa->kasa = 100;
                printf("Przyznano wsparcie 100$.\n");
            } else {
                printf("Gracz wciaz posiada srodki.\n");
            }
            return;
        }
        glowa = glowa->next;
    }
    printf("Nie znaleziono gracza.\n");
}