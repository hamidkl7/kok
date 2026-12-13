#ifndef FACTURE_H
#define FACTURE_H

#define TVA_SERVICES 0.09
#define TVA_TELECOM 0.19

typedef struct {
    char nom[100];
    char numeroCompte[30];
    char periode[50];
} Abonne;

typedef struct {
    char nom[30];
    double consommation;
    double ht;
    double tva;
    double ttc;
} LigneFacture;

double montantElectricite(double kWh);
double montantGaz(double m3);
double montantEau(double m3);
double montantTelephone(int minutes);
double montantInternet(int forfaitMbps);
double calculTVA(double ht, double taux);
void afficherFacture(const Abonne *a, LigneFacture lignes[], int n);
int lireIndex(const char *message);
int lireEntierPositif(const char *message);

#endif
