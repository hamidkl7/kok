#include <stdio.h>
#include <string.h>
#include "facture.h"

static void viderLigne(void) {
    int c; while ((c = getchar()) != '\n' && c != EOF) {}
}

static double lireConsommationIndex(const char *service) {
    int ancien, nouveau;
    do {
        printf("\n%s - ancien index : ", service);
        ancien = lireEntierPositif("");
        printf("%s - nouvel index : ", service);
        nouveau = lireEntierPositif("");
        if (nouveau < ancien)
            printf("Erreur : le nouvel index doit etre >= ancien index.\n");
    } while (nouveau < ancien);
    return (double)(nouveau - ancien);
}

int main(void) {
    int continuer = 1;
    while (continuer) {
        Abonne ab;
        LigneFacture lignes[5];
        int n = 0, choix;
        printf("\n========== FACTURE UNIQUE - MENU ==========\n");
        printf("1. Etablir une facture\n");
        printf("0. Quitter\n");
        choix = lireEntierPositif("Votre choix : ");
        if (choix == 0) break;
        if (choix != 1) { printf("Choix invalide.\n"); continue; }

        viderLigne();
        printf("Nom de l'abonne : ");
        fgets(ab.nom, sizeof(ab.nom), stdin);
        ab.nom[strcspn(ab.nom, "\n")] = '\0';
        printf("Numero de compte : ");
        fgets(ab.numeroCompte, sizeof(ab.numeroCompte), stdin);
        ab.numeroCompte[strcspn(ab.numeroCompte, "\n")] = '\0';
        printf("Periode (ex. Novembre 2026) : ");
        fgets(ab.periode, sizeof(ab.periode), stdin);
        ab.periode[strcspn(ab.periode, "\n")] = '\0';

        printf("\nChoisissez les services a inclure (1=oui, 0=non).\n");
        if (lireEntierPositif("Inclure electricite ? ") == 1) {
            double q = lireConsommationIndex("Electricite");
            lignes[n] = (LigneFacture){"Electricite", q, montantElectricite(q), 0, 0}; n++;
        }
        if (lireEntierPositif("Inclure gaz ? ") == 1) {
            double q = lireConsommationIndex("Gaz");
            lignes[n] = (LigneFacture){"Gaz", q, montantGaz(q), 0, 0}; n++;
        }
        if (lireEntierPositif("Inclure eau ? ") == 1) {
            double q = lireConsommationIndex("Eau");
            lignes[n] = (LigneFacture){"Eau", q, montantEau(q), 0, 0}; n++;
        }
        if (lireEntierPositif("Inclure telephone ? ") == 1) {
            int minutes = lireEntierPositif("Nombre total de minutes utilisees : ");
            lignes[n] = (LigneFacture){"Telephone", (double)minutes, montantTelephone(minutes), 0, 0}; n++;
        }
        if (lireEntierPositif("Inclure Internet ? ") == 1) {
            int forfait;
            do {
                forfait = lireEntierPositif("Forfait (4, 8 ou 20 Mbps) : ");
                if (forfait != 4 && forfait != 8 && forfait != 20)
                    printf("Forfait invalide. Choisissez 4, 8 ou 20.\n");
            } while (forfait != 4 && forfait != 8 && forfait != 20);
            lignes[n] = (LigneFacture){"Internet", (double)forfait, montantInternet(forfait), 0, 0}; n++;
        }

        if (n == 0) printf("\nAucun service selectionne.\n");
        else afficherFacture(&ab, lignes, n);

        continuer = lireEntierPositif("\nFaire une autre facture ? (1 oui / 0 non) : ");
    }
    printf("Au revoir !\n");
    return 0;
}
