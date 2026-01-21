#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "funkcje.h"

#define RED "\033[0;31m"
#define GREEN "\033[0;32m"
#define YELLOW "\033[0;33m"
#define RESET "\033[0m"

void flush() {
    while(getchar() != '\n');
}

void dodaj(Gracz **glowa) {
    Gracz *nowy = (Gracz*)malloc(sizeof(Gracz));
    printf("Nick: ");
    scanf("%s", nowy->nick);
    printf("Rok ur: ");
    scanf("%d", &nowy->rok);
    
    if (nowy->rok > 2008) {
        printf("Wroc po 18 chamie\n");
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
    scanf("%s", cel);
    
    Gracz *curr = *glowa;
    Gracz *prev = NULL;
    
    while (curr != NULL) {
        if (strcmp(curr->nick, cel) == 0) {
            if (prev == NULL) *glowa = curr->next;
            else prev->next = curr->next;
            free(curr);
            printf("Usunieto.\n");
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void edytuj(Gracz *glowa) {
    char cel[50];
    printf("Kogo edytowac: ");
    scanf("%s", cel);
    while (glowa != NULL) {
        if (strcmp(glowa->nick, cel) == 0) {
            printf("Nowa kasa: ");
            scanf("%d", &glowa->kasa);
            return;
        }
        glowa = glowa->next;
    }
}

void wypisz(Gracz *glowa) {
    printf("\n%-15s | %-5s | %-5s\n", "Nick", "Rok", "Kasa");
    while (glowa != NULL) {
        printf("%-15s | %-5d | %-5d\n", glowa->nick, glowa->rok, glowa->kasa);
        glowa = glowa->next;
    }
    printf("\n");
}

void szukaj(Gracz *glowa) {
    char cel[50];
    printf("Szukaj nicku: ");
    scanf("%s", cel);
    while (glowa != NULL) {
        if (strstr(glowa->nick, cel) != NULL) {
            printf("Znaleziono: %s, Kasa: %d\n", glowa->nick, glowa->kasa);
        }
        glowa = glowa->next;
    }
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
    if (!f) return;
    while (glowa != NULL) {
        fprintf(f, "%s %d %d\n", glowa->nick, glowa->rok, glowa->kasa);
        glowa = glowa->next;
    }
    fclose(f);
}

void wczytaj(Gracz **glowa, char *nazwa) {
    FILE *f = fopen(nazwa, "r");
    if (!f) return;
    char n[50]; int r, k;
    while (fscanf(f, "%s %d %d", n, &r, &k) == 3) {
        Gracz *nowy = (Gracz*)malloc(sizeof(Gracz));
        strcpy(nowy->nick, n);
        nowy->rok = r;
        nowy->kasa = k;
        nowy->next = *glowa;
        *glowa = nowy;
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

int losuj() {
    int f = rand() % 13;
    if (f <= 7) return f + 2;
    else if (f <= 11) return 10;
    else return 11;
}

void graj(Gracz *glowa) {
    char cel[50];
    printf("Kto gra (nick): ");
    scanf("%s", cel);
    Gracz *g = glowa;
    while (g != NULL) {
        if (strcmp(g->nick, cel) == 0) break;
        g = g->next;
    }
    if (g == NULL) { printf("Nie ma takiego gracza.\n"); return; }

    int wybor = 0;
    while (wybor != 2) {
        printf(YELLOW "\nGrasz jako: %s | Saldo: %d\n" RESET, g->nick, g->kasa);
        printf("1. Rozdanie\n2. Wyjscie\nWybor: ");
        scanf("%d", &wybor);

        if (wybor == 1) {
            int stawka;
            printf("Stawka: ");
            scanf("%d", &stawka);
            if (stawka > g->kasa || stawka < 1) {
                printf(RED "Bledna stawka.\n" RESET);
                continue;
            }

            int pG = losuj() + losuj();
            int pK = losuj();
            printf("Masz: %d | Krupier: %d\n", pG, pK);

            if (pG == 21) {
                printf(GREEN "Blackjack!\n" RESET);
                g->kasa += (stawka * 1.5);
            } else {
                int dec = 1;
                while (pG < 21 && dec == 1) {
                    printf("1. Dobierz 2. Stop: ");
                    scanf("%d", &dec);
                    if (dec == 1) {
                        pG += losuj();
                        printf("Masz: %d\n", pG);
                    }
                }
                if (pG > 21) {
                    printf(RED "Lipa! Przegrales.\n" RESET);
                    g->kasa -= stawka;
                } else {
                    while (pK < 17) pK += losuj();
                    printf("Krupier ma: %d\n", pK);
                    if (pK > 21 || pG > pK) {
                        printf(GREEN "Wygrywasz!\n" RESET);
                        g->kasa += stawka;
                    } else if (pG < pK) {
                        printf(RED "Przegrywasz.\n" RESET);
                        g->kasa -= stawka;
                    } else {
                        printf("Remis.\n");
                    }
                }
            }
        }
    }
}