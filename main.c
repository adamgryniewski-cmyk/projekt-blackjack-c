#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "funkcje.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uzycie: %s baza.txt\n", argv[0]);
        return 1;
    }

    srand(time(NULL));
    Gracz *baza = NULL;
    wczytaj(&baza, argv[1]);

    int opcja = 0;
    while (opcja != 11) {
        printf("\n--- Kasyno Online ---\n");
        printf("1. Dodaj gracza\n");
        printf("2. Usun gracza\n");
        printf("3. Edytuj gracza\n");
        printf("4. Lista graczy\n");
        printf("5. Szukaj\n");
        printf("6. Sortuj (Nick)\n");
        printf("7. Sortuj (Kasa)\n");
        printf("8. Ranking (TOP 3)\n");
        printf("9. Pozyczka (Reset salda)\n");
        printf("10. GRA (BlackJack)\n");
        printf("11. Zapisz i wyjdz\n");
        printf("Wybor: ");
        
        if (scanf("%d", &opcja) != 1) {
            int c;
            while((c = getchar()) != '\n' && c != EOF);
            continue;
        }

        switch (opcja) {
            case 1: dodaj(&baza); break;
            case 2: usun(&baza); break;
            case 3: edytuj(baza); break;
            case 4: wypisz(baza); break;
            case 5: szukaj(baza); break;
            case 6: sortujNick(baza); break;
            case 7: sortujKasa(baza); break;
            case 8: ranking(baza); break;
            case 9: pozyczka(baza); break;
            case 10: graj(baza); break;
            case 11: zapisz(baza, argv[1]); break;
            default: printf("Zla opcja.\n");
        }
    }
    czysc(&baza);
    return 0;
}