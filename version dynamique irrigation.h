#ifndef IRRIGATION_H_INCLUDED
#define IRRIGATION_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Couleurs ANSI (Bonus) */
#define ROUGE   "\033[1;31m"
#define VERT    "\033[1;32m"
#define JAUNE   "\033[1;33m"
#define BLEU    "\033[1;36m"
#define RESET   "\033[0m"

/* ==================== STRUCTURES (LISTES CHAINEES) ==================== */
typedef struct Capteur
{
    int id_capteur;
    float longitude;
    float latitude;
    int id_parcelle;
    int etat;
    struct Capteur *suivant;
} Capteur;

typedef struct Parcelle
{
    int id_parcelle;
    char nom_parcelle[20];
    float seuil_irrigation_min;
    struct Parcelle *suivant;
} Parcelle;

typedef struct Historique
{
    int id_releve;
    int id_capteur;
    char date_hr[25];
    float val_hum;
    struct Historique *suivant;
} Historique;

/* ==================== GESTION DES PARCELLES ==================== */
Parcelle* rechercherParcelleParID(Parcelle *tete, int id);
void ajouterParcelle(Parcelle **tete);
void modifierParcelle(Parcelle *tete);
void supprimerParcelle(Parcelle **teteP, Capteur **teteC);
void afficherParcelles(Parcelle *teteP, Capteur *teteC);

/* ==================== GESTION DES CAPTEURS ==================== */
Capteur* rechercherCapteurPtrParID(Capteur *tete, int id);
void ajouterCapteur(Capteur **teteC, Parcelle *teteP);
void modifierCapteur(Capteur *teteC, Parcelle *teteP);
void supprimerCapteur(Capteur **teteC);
void afficherCapteurs(Capteur *teteC);

/* ==================== RELEVES ET SIMULATION ==================== */
void enregistrerReleve(int id_capteur, float humidite, Historique **teteR);
void declencherReleve(Capteur *teteC, Parcelle *teteP, Historique **teteR);
void simulerCampagne(Parcelle *teteP, Capteur *teteC, Historique **teteR);
void afficherDernierEtat(Capteur *teteC, Historique *teteR);

/* ==================== STATISTIQUES ET HISTORIQUE ==================== */
void consulterHistorique(Historique *teteR);
void statistiquesAvancees(Parcelle *teteP, Capteur *teteC, Historique *teteR);
void afficherParcellesPrioritaires(Parcelle *teteP, Capteur *teteC, Historique *teteR);
void trierReleves(Historique **teteR);
void rechercherCapteurParID(int id, Capteur *teteC);
void rechercherCapteurParCoordonnees(float longitude, float latitude, Capteur *teteC);

/* ==================== PERSISTANCE FICHIERS (.txt) & MEMOIRE ==================== */
void chargerDonnees(Parcelle **teteP, Capteur **teteC, Historique **teteR);
void sauvegarderDonnees(Parcelle *teteP, Capteur *teteC, Historique *teteR);
void libererMemoire(Parcelle **teteP, Capteur **teteC, Historique **teteR);
void quitter(Parcelle **teteP, Capteur **teteC, Historique **teteR);

#endif
