#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "irrigation.h"

void gestiondesparcellesetchamps(Parcelle **parcelles, Capteur **capteurs);
void gestiondescapteursdhumidite(Capteur **capteurs, Parcelle *parcelles);
void Relevesetsimulationdirrigation(Capteur *capteurs, Parcelle *parcelles, Historique **releves);
void Statistiquesethistorique(Parcelle *parcelles, Capteur *capteurs, Historique **releves);

int main(void)
{
    Parcelle *parcelles = NULL;
    Capteur *capteurs = NULL;
    Historique *releves = NULL;
    int choix;

    srand((unsigned int)time(NULL));

    /* Chargement automatique des donnees depuis les fichiers .txt */
    chargerDonnees(&parcelles, &capteurs, &releves);

    do
    {
        time_t secondes;
        time(&secondes);
        struct tm instant = *localtime(&secondes);

        printf(BLEU "\n===== MENU PRINCIPAL - IRRIGATION INTELLIGENTE =====\n" RESET);
        printf("*** %02d/%02d/%04d *** %02d:%02d:%02d ***\n",
               instant.tm_mday, instant.tm_mon + 1, instant.tm_year + 1900,
               instant.tm_hour, instant.tm_min, instant.tm_sec);
        printf("1. Gestion des parcelles et champs\n");
        printf("2. Gestion des capteurs d'humidite\n");
        printf("3. Releves et simulation d'irrigation\n");
        printf("4. Statistiques et historique\n");
        printf("0. Quitter\n");

        printf("\nDonner votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                gestiondesparcellesetchamps(&parcelles, &capteurs);
                break;

            case 2:
                gestiondescapteursdhumidite(&capteurs, parcelles);
                break;

            case 3:
                Relevesetsimulationdirrigation(capteurs, parcelles, &releves);
                break;

            case 4:
                Statistiquesethistorique(parcelles, capteurs, &releves);
                break;

            case 0:
                quitter(&parcelles, &capteurs, &releves);
                break;

            default:
                printf(ROUGE "Choix invalide !\n" RESET);
        }
    } while (choix != 0);

    return 0;
}

/* ==================== 1. GESTION DES PARCELLES ==================== */
void gestiondesparcellesetchamps(Parcelle **parcelles, Capteur **capteurs)
{
    int choix;
    do
    {
        printf(BLEU "\n===== GESTION DES PARCELLES =====\n" RESET);
        printf("1. Ajouter une parcelle\n");
        printf("2. Modifier une parcelle\n");
        printf("3. Supprimer une parcelle\n");
        printf("4. Afficher les parcelles\n");
        printf("0. Retour au menu principal\n");

        printf("Donner votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                ajouterParcelle(parcelles);
                break;

            case 2:
                modifierParcelle(*parcelles);
                break;

            case 3:
                supprimerParcelle(parcelles, capteurs);
                break;

            case 4:
                afficherParcelles(*parcelles, *capteurs);
                break;

            case 0:
                printf("Retour au menu principal...\n");
                break;

            default:
                printf(ROUGE "Choix invalide !\n" RESET);
        }
    } while (choix != 0);
}

/* ==================== 2. GESTION DES CAPTEURS ==================== */
void gestiondescapteursdhumidite(Capteur **capteurs, Parcelle *parcelles)
{
    int choix;
    do
    {
        printf(BLEU "\n===== GESTION DES CAPTEURS =====\n" RESET);
        printf("1. Ajouter un capteur\n");
        printf("2. Modifier un capteur\n");
        printf("3. Supprimer un capteur\n");
        printf("4. Afficher les capteurs\n");
        printf("0. Retour au menu principal\n");

        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                ajouterCapteur(capteurs, parcelles);
                break;

            case 2:
                modifierCapteur(*capteurs, parcelles);
                break;

            case 3:
                supprimerCapteur(capteurs);
                break;

            case 4:
                afficherCapteurs(*capteurs);
                break;

            case 0:
                printf("Retour au menu principal...\n");
                break;

            default:
                printf(ROUGE "Choix invalide !\n" RESET);
        }
    } while (choix != 0);
}

/* ==================== 3. RELEVES ET SIMULATION ==================== */
void Relevesetsimulationdirrigation(Capteur *capteurs, Parcelle *parcelles, Historique **releves)
{
    int choix;
    do
    {
        printf(BLEU "\n===== RELEVES ET SIMULATION =====\n" RESET);
        printf("1. Declencher un releve d'humidite\n");
        printf("2. Simuler une campagne de releves\n");
        printf("3. Afficher le dernier etat d'humidite enregistre pour chaque capteur\n");
        printf("0. Retour au menu principal\n");

        printf("Donner votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                declencherReleve(capteurs, parcelles, releves);
                break;

            case 2:
                simulerCampagne(parcelles, capteurs, releves);
                break;

            case 3:
                afficherDernierEtat(capteurs, *releves);
                break;

            case 0:
                printf("Retour au menu principal...\n");
                break;

            default:
                printf(ROUGE "Choix invalide !\n" RESET);
        }
    } while (choix != 0);
}

/* ==================== 4. STATISTIQUES ET HISTORIQUE ==================== */
void Statistiquesethistorique(Parcelle *parcelles, Capteur *capteurs, Historique **releves)
{
    int choix;
    do
    {
        printf(BLEU "\n===== STATISTIQUES ET HISTORIQUE =====\n" RESET);
        printf("1. Consulter l'historique des releves sur une periode donnee\n");
        printf("2. Calculer les statistiques (Moyenne, Min, Max - Global / Capteur / Parcelle)\n");
        printf("3. Afficher les parcelles prioritaires\n");
        printf("4. Trier les releves\n");
        printf("5. Rechercher un capteur par ID\n");
        printf("6. Rechercher un capteur par coordonnees\n");
        printf("0. Retour au menu principal\n");

        printf("Donner votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                consulterHistorique(*releves);
                break;

            case 2:
                statistiquesAvancees(parcelles, capteurs, *releves);
                break;

            case 3:
                afficherParcellesPrioritaires(parcelles, capteurs, *releves);
                break;

            case 4:
                trierReleves(releves);
                break;

            case 5:
            {
                int id;
                printf("Donner l'ID du capteur : ");
                scanf("%d", &id);
                rechercherCapteurParID(id, capteurs);
                break;
            }

            case 6:
            {
                float longitude, latitude;
                printf("Donner la longitude : ");
                scanf("%f", &longitude);
                printf("Donner la latitude : ");
                scanf("%f", &latitude);
                rechercherCapteurParCoordonnees(longitude, latitude, capteurs);
                break;
            }

            case 0:
                printf("Retour au menu principal...\n");
                break;

            default:
                printf(ROUGE "Choix invalide !\n" RESET);
        }
    } while (choix != 0);
}
