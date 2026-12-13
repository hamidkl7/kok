#include <stdio.h>
#include "facture.h"

/* Tarification progressive : seule la quantité de chaque tranche est tarifée. */
double montantElectricite(double q) {
    double ht = 100.0; /* frais fixes */
    if (q <= 100) ht += q * 2.0;
    else if (q <= 300) ht += 100 * 2.0 + (q - 100) * 4.0;
    else ht += 100 * 2.0 + 200 * 4.0 + (q - 300) * 6.0;
    return ht;
}

double montantGaz(double q) {
    double ht = 50.0; /* frais fixes */
    if (q <= 100) ht += q * 1.5;
    else if (q <= 300) ht += 100 * 1.5 + (q - 100) * 3.0;
    else ht += 100 * 1.5 + 200 * 3.0 + (q - 300) * 4.5;
    return ht;
}

double montantEau(double q) {
    double consommation;
    if (q <= 20) consommation = q * 6.0;
    else if (q <= 40) consommation = 20 * 6.0 + (q - 20) * 20.0;
    else consommation = 20 * 6.0 + 20 * 20.0 + (q - 40) * 40.0;
    return consommation + consommation * 0.10 + 100.0; /* assainissement + fixe */
}

double montantTelephone(int minutes) {
    int sup = minutes > 100 ? minutes - 100 : 0;
    return 600.0 + sup * 3.0;
}

double montantInternet(int forfaitMbps) {
    switch (forfaitMbps) {
        case 4: return 1000.0;
        case 8: return 1500.0;
        case 20: return 2500.0;
        default: return -1.0;
    }
}

double calculTVA(double ht, double taux) {
    return ht * taux;
}

void afficherFacture(const Abonne *a, LigneFacture lignes[], int n) {
    double totalHT = 0, totalTVA = 0, totalTTC = 0;
    int i;
    printf("\n====================== FACTURE UNIQUE ======================\n");
    printf("Abonne : %s | Compte : %s\nPeriode : %s\n", a->nom, a->numeroCompte, a->periode);
    printf("-----------------------------------------------------------\n");
    printf("%-18s %12s %12s %12s\n", "Service", "HT (DA)", "TVA (DA)", "TTC (DA)");
    printf("-----------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        lignes[i].tva = lignes[i].ht * (i == 3 || i == 4 ? TVA_TELECOM : TVA_SERVICES);
        lignes[i].ttc = lignes[i].ht + lignes[i].tva;
        printf("%-18s %12.2f %12.2f %12.2f\n", lignes[i].nom,
               lignes[i].ht, lignes[i].tva, lignes[i].ttc);
        totalHT += lignes[i].ht;
        totalTVA += lignes[i].tva;
        totalTTC += lignes[i].ttc;
    }
    printf("-----------------------------------------------------------\n");
    printf("%-18s %12.2f %12.2f %12.2f\n", "TOTAL", totalHT, totalTVA, totalTTC);
    printf("===========================================================\n");
}

int lireEntierPositif(const char *message) {
    int valeur;
    do {
        printf("%s", message);
        if (scanf("%d", &valeur) != 1) {
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            valeur = -1;
        }
        if (valeur < 0) printf("Valeur invalide. Reessayez.\n");
    } while (valeur < 0);
    return valeur;
}

int lireIndex(const char *message) {
    return lireEntierPositif(message);
}
