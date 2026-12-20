 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

typedef struct {
    int ID;
    char meno[30];
    int vek;
    int diagnoza;
} Pacient;

int nacitajRiadok(char vstup[], int velkost) {
    if (fgets(vstup, velkost, stdin) == NULL) {
        return 0;
    }
    char *novyRiadok = strchr(vstup, '\n');
    if (novyRiadok != NULL) {
        *novyRiadok = '\0';
    } else {
        int znak;
        while ((znak = getchar()) != '\n' && znak != EOF) {
        }
        if (strlen(vstup) == velkost - 1) {
            printf("CHYBA! Vstup je prilis dlhy.\n");
            return -1;
        }
    }

    return 1;
}
int nacitajCislo(const char *sprava, int minimum, int maximum, int *vysledok) {

    char vstup[100];
    char *koniec;
    long cislo;

    while (1) {
        printf("%s", sprava);
        int stav = nacitajRiadok(vstup, sizeof(vstup));
        if (stav == 0) return 0;
        if (stav == -1) continue;
        errno = 0;
        cislo = strtol(vstup, &koniec, 10);
        while (isspace((unsigned char)*koniec)) {
            koniec++;
        }

        if (koniec == vstup || *koniec != '\0' || errno == ERANGE) {
            printf("CHYBA! Zadaj iba cele cislo.\n");
            continue;
        }
        if (cislo < minimum || cislo > maximum) {
            printf("CHYBA! Zadaj cislo od %d do %d.\n", minimum, maximum);
            continue;
        }

        *vysledok = (int)cislo;
        return 1;
    }
}

int main() {
    Pacient *pacienti = NULL;
    int pocet = 0;
    int pokracovat = 1;
    char vstup[100];
    srand(time(NULL));
    while (pokracovat == 1) {
        printf("\n--- NOVY PACIENT ---\n");

     
        char meno[30];

        while (1) {

            printf("Zadaj meno: ");

            int stav = nacitajRiadok(meno, sizeof(meno));
            if (stav == 0) goto koniec;
            if (stav == -1) continue;
            if (strlen(meno) == 0) {
                printf("CHYBA! Meno nemoze byt prazdne.\n");
                continue;
            }
            int chyba = 0;

            for (int i = 0; meno[i] != '\0'; i++) {
                if (isdigit((unsigned char)meno[i])) {
                    chyba = 1;
                    break;
                }
            }
            if (chyba) {
                printf("CHYBA! Meno nesmie obsahovat cisla.\n");
                continue;
            }
            break;
        }
        int vek;
        if (!nacitajCislo("Zadaj vek: ", 0, 120, &vek)) {
            goto koniec;
        }

        int diagnoza;
        if (!nacitajCislo("Zadaj diagnozu: ", 1, 9999, &diagnoza)) {
            goto koniec;
        }
        Pacient *temp = realloc(pacienti, (pocet + 1) * sizeof(Pacient));
        if (temp == NULL) {
            printf("Chyba alokacie pamate!\n");
            goto koniec;
        }

        pacienti = temp;

        strcpy(pacienti[pocet].meno, meno);

        pacienti[pocet].vek = vek;
        pacienti[pocet].diagnoza = diagnoza;
        pacienti[pocet].ID = rand() % 9000 + 1000;
        printf("\nPacient bol ulozeny!\n");
        printf("Jeho ID je: %d\n", pacienti[pocet].ID);
        pocet++;

        if (!nacitajCislo(
            "\nChces pridat dalsieho pacienta? (1 = ano, 0 = nie): ",
            0, 1, &pokracovat)) {
            goto koniec;
        }
    }

    printf("\n========== DATABAZA PACIENTOV ==========\n");

    for (int i = 0; i < pocet; i++) {
        printf("\nID: %d\n", pacienti[i].ID);
        printf("Meno: %s\n", pacienti[i].meno);
        printf("Vek: %d\n", pacienti[i].vek);
        printf("Diagnoza: %d\n", pacienti[i].diagnoza);
        printf("----------------------------------\n");
    }

koniec:
    free(pacienti);
    return 0;
}
