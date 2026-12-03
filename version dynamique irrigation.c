#include "irrigation.h"

/* ==================== OUTILS DE RECHERCHE ==================== */
Parcelle* rechercherParcelleParID(Parcelle *tete, int id)
{
    while (tete != NULL)
    {
        if (tete->id_parcelle == id)
            return tete;
        tete = tete->suivant;
    }
    return NULL;
}

Capteur* rechercherCapteurPtrParID(Capteur *tete, int id)
{
    while (tete != NULL)
    {
        if (tete->id_capteur == id)
            return tete;
        tete = tete->suivant;
    }
    return NULL;
}

/* ==================== 1. GESTION DES PARCELLES ==================== */
void ajouterParcelle(Parcelle **tete)
{
    int id;
    printf("Donner ID parcelle : ");
    scanf("%d", &id);

    if (rechercherParcelleParID(*tete, id) != NULL)
    {
        printf(ROUGE "La parcelle existe deja.\n" RESET);
        return;
    }

    Parcelle *nouv = (Parcelle*)malloc(sizeof(Parcelle));
    if (!nouv)
    {
        printf(ROUGE "Erreur d'allocation memoire.\n" RESET);
        return;
    }

    nouv->id_parcelle = id;
    printf("Donner nom parcelle (sans espaces) : ");
    scanf("%19s", nouv->nom_parcelle);
    printf("Donner seuil d'irrigation min (0 - 100) : ");
    scanf("%f", &nouv->seuil_irrigation_min);

    nouv->suivant = *tete;
    *tete = nouv;

    printf(VERT "Parcelle ajoutee avec succes.\n" RESET);
}

void modifierParcelle(Parcelle *tete)
{
    int id;
    printf("Donner l'identifiant de la parcelle a modifier : ");
    scanf("%d", &id);

    Parcelle *p = rechercherParcelleParID(tete, id);
    if (p == NULL)
    {
        printf(ROUGE "Identifiant introuvable.\n" RESET);
        return;
    }

    printf("Donner nouveau nom : ");
    scanf("%19s", p->nom_parcelle);
    printf("Donner nouveau seuil d'irrigation min : ");
    scanf("%f", &p->seuil_irrigation_min);

    printf(VERT "Parcelle modifiee avec succes.\n" RESET);
}

void supprimerParcelle(Parcelle **teteP, Capteur **teteC)
{
    int id;
    printf("Donner l'identifiant de la parcelle a supprimer : ");
    scanf("%d", &id);
    if (rechercherParcelleParID(*teteP, id) == NULL)
    {
        printf(ROUGE "Parcelle introuvable.\n" RESET);
        return;
    }
    Parcelle *precedent = NULL;
    Parcelle *courant = *teteP;

    while (courant != NULL)
    {
        if (courant->id_parcelle == id)
        {
            if (precedent == NULL)
            {
                *teteP = courant->suivant;
            }
            else
            {
                precedent->suivant = courant->suivant;
            }

            free(courant);
            break;
        }
        else
        {
            precedent = courant;
        }
        courant = courant->suivant;
    }
    Capteur *c = *teteC, *precC = NULL;
    while (c != NULL)
    {
        if (c->id_parcelle == id)
        {
            Capteur *aSupprimer = c;
            if (precC == NULL)
                *teteC = c->suivant;
            else
                precC->suivant = c->suivant;
            c = c->suivant;
            free(aSupprimer);
        }
        else
        {
            precC = c;
            c = c->suivant;
        }
    }

    printf(VERT "Parcelle et ses capteurs associes supprimes avec succes.\n" RESET);
}
void afficherParcelles(Parcelle *teteP, Capteur *teteC)
{
    if (teteP == NULL)
    {
        printf(JAUNE "Aucune parcelle enregistree.\n" RESET);
        return;
    }

    Parcelle *p = teteP;
    int num = 1;
    while (p != NULL)
    {
        printf(BLEU "\n--- Parcelle #%d ---\n" RESET, num++);
        printf("ID : %d | Nom : %s | Seuil : %.2f %%\n", p->id_parcelle, p->nom_parcelle, p->seuil_irrigation_min);

        int nb = 0;
        Capteur *c = teteC;
        while (c != NULL)
        {
            if (c->id_parcelle == p->id_parcelle)
            {
                printf("   -> Capteur ID : %d | GPS : (%.4f, %.4f) | Etat : %s\n",
                       c->id_capteur, c->latitude, c->longitude, c->etat ? "Actif" : "Inactif");
                nb++;
            }
            c = c->suivant;
        }
        if (nb == 0)
            printf("   (Aucun capteur associe)\n");

        p = p->suivant;
    }
}

/* ==================== 2. GESTION DES CAPTEURS ==================== */
void ajouterCapteur(Capteur **teteC, Parcelle *teteP)
{
    int id, idP;
    printf("Donner ID capteur : ");
    scanf("%d", &id);

    if (rechercherCapteurPtrParID(*teteC, id) != NULL)
    {
        printf(ROUGE "Ce capteur existe deja.\n" RESET);
        return;
    }

    printf("Donner ID de la parcelle associee : ");
    scanf("%d", &idP);
    if (rechercherParcelleParID(teteP, idP) == NULL)
    {
        printf(ROUGE "Parcelle introuvable. Creez la parcelle d'abord.\n" RESET);
        return;
    }

    Capteur *nouv = (Capteur*)malloc(sizeof(Capteur));
    if (!nouv) return;

    nouv->id_capteur = id;
    nouv->id_parcelle = idP;
    printf("Donner longitude du capteur : ");
    scanf("%f", &nouv->longitude);
    printf("Donner latitude du capteur : ");
    scanf("%f", &nouv->latitude);
    printf("Donner etat du capteur (1 = actif, 0 = inactif) : ");
    scanf("%d", &nouv->etat);

    nouv->suivant = *teteC;
    *teteC = nouv;

    printf(VERT "Capteur ajoute avec succes.\n" RESET);
}

void modifierCapteur(Capteur *teteC, Parcelle *teteP)
{
    int id;
    printf("Donner l'ID du capteur a modifier : ");
    scanf("%d", &id);

    Capteur *c = rechercherCapteurPtrParID(teteC, id);
    if (c == NULL)
    {
        printf(ROUGE "Aucun capteur trouve avec cet ID.\n" RESET);
        return;
    }

    int nouvIdP;
    printf("Donner le nouvel ID de parcelle : ");
    scanf("%d", &nouvIdP);
    if (rechercherParcelleParID(teteP, nouvIdP) == NULL)
    {
        printf(ROUGE "Parcelle cible introuvable.\n" RESET);
        return;
    }

    c->id_parcelle = nouvIdP;
    printf("Donner la nouvelle latitude : ");
    scanf("%f", &c->latitude);
    printf("Donner la nouvelle longitude : ");
    scanf("%f", &c->longitude);
    printf("Donner le nouvel etat (1 = actif, 0 = inactif) : ");
    scanf("%d", &c->etat);

    printf(VERT "Capteur modifie avec succes.\n" RESET);
}

void supprimerCapteur(Capteur **teteC)
{
    int id;
    printf("Donner ID du capteur a supprimer : ");
    scanf("%d", &id);

    if (rechercherCapteurPtrParID(*teteC, id) == NULL)
    {
        printf(ROUGE "Ce capteur n'existe pas.\n" RESET);
        return;
    }
    Capteur *precedent = NULL;
    Capteur *courant = *teteC;

    while (courant != NULL)
    {
        if (courant->id_capteur == id)
        {
            if (precedent == NULL)//cas special: si elle est la premier capteur dans la liste
            {
                *teteC = courant->suivant;
            }
            else
            {
                precedent->suivant = courant->suivant;
            }

            free(courant); 
            break;
        }
        else
        {
            precedent = courant;
        }

        courant = courant->suivant;
    }

    printf(VERT "Capteur supprime avec succes.\n" RESET);
}

void afficherCapteurs(Capteur *teteC)
{
    if (teteC == NULL)
    {
        printf(JAUNE "Aucun capteur enregistre.\n" RESET);
        return;
    }

    int mode;
    printf("1. Afficher tous les capteurs\n");
    printf("2. Filtrer par ID de parcelle\n");
    printf("Votre choix : ");
    scanf("%d", &mode);

    int id_parc = -1;
    if (mode == 2)
    {
        printf("Donner l'ID de la parcelle : ");
        scanf("%d", &id_parc);
    }
    else if (mode != 1)
    {
        printf(ROUGE "Choix invalide.\n" RESET);
        return;
    }

    int trouve = 0;
    Capteur *c = teteC;
    while (c != NULL)
    {
        if (mode == 1 || c->id_parcelle == id_parc)
        {
            printf("ID Capteur : %d | Parcelle : %d | GPS : (%.4f, %.4f) | Etat : %d\n",
                   c->id_capteur, c->id_parcelle, c->latitude, c->longitude, c->etat);
            trouve = 1;
        }
        c = c->suivant;
    }

    if (!trouve)
        printf(JAUNE "Aucun capteur trouve.\n" RESET);
}

/* ==================== 3. RELEVES ET SIMULATION ==================== */
void enregistrerReleve(int id_capteur, float humidite, Historique **teteR)
{
    Historique *nouv = (Historique*)malloc(sizeof(Historique));
    if (!nouv) return;

    int maxId = 0;
    Historique *tmp = *teteR;
    while (tmp != NULL)
    {
        if (tmp->id_releve > maxId)
            maxId = tmp->id_releve;
        tmp = tmp->suivant;
    }

    nouv->id_releve = maxId + 1;
    nouv->id_capteur = id_capteur;
    nouv->val_hum = humidite;

    time_t secondes;
    time(&secondes);
    struct tm instant = *localtime(&secondes);
    sprintf(nouv->date_hr, "%02d/%02d/%04d %02d:%02d:%02d",
            instant.tm_mday, instant.tm_mon + 1, instant.tm_year + 1900,
            instant.tm_hour, instant.tm_min, instant.tm_sec);

    /* Insertion en tete : le plus recent est toujours en premier */
    nouv->suivant = *teteR;
    *teteR = nouv;
}

void declencherReleve(Capteur *teteC, Parcelle *teteP, Historique **teteR)
{
    int id;
    printf("Donner l'ID du capteur : ");
    scanf("%d", &id);

    Capteur *c = rechercherCapteurPtrParID(teteC, id);
    if (c == NULL)
    {
        printf(ROUGE "Capteur introuvable !\n" RESET);
        return;
    }

    Parcelle *p = rechercherParcelleParID(teteP, c->id_parcelle);
    if (p == NULL)
    {
        printf(ROUGE "Parcelle associee introuvable !\n" RESET);
        return;
    }

    float humidite = (float)(rand() % 101);
    printf("\nHumidite mesuree : %.2f %% (Seuil : %.2f %%)\n", humidite, p->seuil_irrigation_min);

    if (humidite < p->seuil_irrigation_min)
        printf(ROUGE "Diagnostic : Il faut irriguer le champ (Ouverture vanne)\n" RESET);
    else
        printf(VERT "Diagnostic : Le champ est encore humide\n" RESET);

    enregistrerReleve(id, humidite, teteR);
    printf("Releve enregistre avec succes !\n");
}

void simulerCampagne(Parcelle *teteP, Capteur *teteC, Historique **teteR)
{
    int id;
    printf("Donner l'ID de la parcelle : ");
    scanf("%d", &id);

    Parcelle *p = rechercherParcelleParID(teteP, id);
    if (p == NULL)
    {
        printf(ROUGE "Parcelle introuvable !\n" RESET);
        return;
    }

    printf(BLEU "Parcelle : %s (Seuil : %.2f %%)\n" RESET, p->nom_parcelle, p->seuil_irrigation_min);

    int nb = 0;
    Capteur *c = teteC;
    while (c != NULL)
    {
        if (c->id_parcelle == id)
        {
            nb++;
            float humidite = (float)(rand() % 101);
            printf("\nCapteur ID : %d -> Humidite : %.2f %%\n", c->id_capteur, humidite);
            if (humidite < p->seuil_irrigation_min)
                printf(ROUGE "Diagnostic : Il faut irriguer le champ\n" RESET);
            else
                printf(VERT "Diagnostic : Le champ est encore humide\n" RESET);

            enregistrerReleve(c->id_capteur, humidite, teteR);
        }
        c = c->suivant;
    }

    if (nb == 0)
        printf(JAUNE "Aucun capteur dans cette parcelle.\n" RESET);
    else
        printf(VERT "\nCampagne terminee (%d releves effectues) !\n" RESET, nb);
}

void afficherDernierEtat(Capteur *teteC, Historique *teteR)
{
    if (teteC == NULL)
    {
        printf(JAUNE "Aucun capteur enregistre.\n" RESET);
        return;
    }

    Capteur *c = teteC;
    while (c != NULL)
    {
        Historique *r = teteR;
        int trouve = 0;
        /* Comme les releves sont inseres en tete, le 1er rencontre est le dernier enregistre */
        while (r != NULL)
        {
            if (r->id_capteur == c->id_capteur)
            {
                printf("\nCapteur ID : %d | Derniere humidite : %.2f %% | Date : %s\n",
                       c->id_capteur, r->val_hum, r->date_hr);
                trouve = 1;
                break;
            }
            r = r->suivant;
        }
        if (!trouve)
            printf("\nCapteur ID : %d -> Aucun releve disponible.\n", c->id_capteur);

        c = c->suivant;
    }
}

/* ==================== 4. STATISTIQUES ET HISTORIQUE ==================== */
void consulterHistorique(Historique *teteR)
{
    if (teteR == NULL)
    {
        printf(JAUNE "Aucun releve dans l'historique.\n" RESET);
        return;
    }

    int j1, m1, a1, j2, m2, a2;
    char dateDebut[20], dateFin[20];

    printf("Donner la date de debut (jj/mm/aaaa) : ");
    scanf("%19s", dateDebut);
    printf("Donner la date de fin (jj/mm/aaaa) : ");
    scanf("%19s", dateFin);

    sscanf(dateDebut, "%d/%d/%d", &j1, &m1, &a1);
    sscanf(dateFin, "%d/%d/%d", &j2, &m2, &a2);

    int debut = a1 * 10000 + m1 * 100 + j1;
    int fin = a2 * 10000 + m2 * 100 + j2;
    int trouves = 0;

    Historique *r = teteR;
    while (r != NULL)
    {
        int jour, mois, annee;
        sscanf(r->date_hr, "%d/%d/%d", &jour, &mois, &annee);
        int dateReleve = annee * 10000 + mois * 100 + jour;

        if (dateReleve >= debut && dateReleve <= fin)
        {
            printf("ID releve : %d | Capteur : %d | Date : %s | Humidite : %.2f %%\n",
                   r->id_releve, r->id_capteur, r->date_hr, r->val_hum);
            trouves++;
        }
        r = r->suivant;
    }

    if (trouves == 0)
        printf(JAUNE "Aucun releve trouve sur cette periode.\n" RESET);
}

/* Statistiques : Global, par Capteur ou par Parcelle */
void statistiquesAvancees(Parcelle *teteP, Capteur *teteC, Historique *teteR)
{
    if (teteR == NULL)
    {
        printf(JAUNE "Aucun releve disponible !\n" RESET);
        return;
    }

    int mode, idCible = -1;
    printf("\n1. Statistiques globales\n");
    printf("2. Statistiques par capteur\n");
    printf("3. Statistiques par parcelle\n");
    printf("Votre choix : ");
    scanf("%d", &mode);

    if (mode == 2)
    {
        printf("Donner ID capteur : ");
        scanf("%d", &idCible);
    }
    else if (mode == 3)
    {
        printf("Donner ID parcelle : ");
        scanf("%d", &idCible);
    }
    else if (mode != 1)
    {
        printf(ROUGE "Choix invalide.\n" RESET);
        return;
    }

    float somme = 0, min = 101.0f, max = -1.0f;
    int count = 0;

    Historique *r = teteR;
    while (r != NULL)
    {
        int inclure = 0;
        if (mode == 1)
        {
            inclure = 1;
        }
        else if (mode == 2 && r->id_capteur == idCible)
        {
            inclure = 1;
        }
        else if (mode == 3)
        {
            Capteur *c = rechercherCapteurPtrParID(teteC, r->id_capteur);
            if (c != NULL && c->id_parcelle == idCible)
                inclure = 1;
        }

        if (inclure)
        {
            somme += r->val_hum;
            if (r->val_hum < min) min = r->val_hum;
            if (r->val_hum > max) max = r->val_hum;
            count++;
        }
        r = r->suivant;
    }

    if (count == 0)
    {
        printf(JAUNE "Aucun releve correspondant trouve.\n" RESET);
        return;
    }

    printf(BLEU "\n--- Resultats (%d releves) ---\n" RESET, count);
    printf("Moyenne : %.2f %%\n", somme / count);
    printf("Minimum : %.2f %%\n", min);
    printf("Maximum : %.2f %%\n", max);
}

void afficherParcellesPrioritaires(Parcelle *teteP, Capteur *teteC, Historique *teteR)
{
    if (teteR == NULL || teteP == NULL)
    {
        printf(JAUNE "Donnees insuffisantes.\n" RESET);
        return;
    }

    int prioritaire = 0;
    printf(ROUGE "\n===== PARCELLES PRIORITAIRES =====\n" RESET);

    Parcelle *p = teteP;
    while (p != NULL)
    {
        int besoin = 0;
        Capteur *c = teteC;
        while (c != NULL)
        {
            if (c->id_parcelle == p->id_parcelle)
            {
                Historique *r = teteR;
                while (r != NULL)
                {
                    if (r->id_capteur == c->id_capteur)
                    {
                        if (r->val_hum < p->seuil_irrigation_min)
                            besoin = 1;
                        break; /* On verifie uniquement le dernier releve du capteur */
                    }
                    r = r->suivant;
                }
            }
            if (besoin) break;
            c = c->suivant;
        }

        if (besoin)
        {
            printf(ROUGE "ID parcelle : %d | Nom : %s | Seuil : %.2f %% -> Irrigation urgente !\n" RESET,
                   p->id_parcelle, p->nom_parcelle, p->seuil_irrigation_min);
            prioritaire = 1;
        }
        p = p->suivant;
    }

    if (!prioritaire)
        printf(VERT "Aucune parcelle prioritaire.\n" RESET);
}

void trierReleves(Historique **teteR)
{
    if (*teteR == NULL || (*teteR)->suivant == NULL)
    {
        printf(JAUNE "Pas assez de releves pour trier.\n" RESET);
        return;
    }

    int choix;
    printf("\n===== TRI DES RELEVES =====\n");
    printf("1. Trier par date\n");
    printf("2. Trier par humidite croissante\n");
    printf("3. Trier par humidite decroissante\n");
    printf("Votre choix : ");
    scanf("%d", &choix);

    if (choix < 1 || choix > 3)
    {
        printf(ROUGE "Choix invalide !\n" RESET);
        return;
    }

    int permute;
    Historique *ptr;
    Historique *dernier = NULL;

    do
    {
        permute = 0;
        ptr = *teteR;

        while (ptr->suivant != dernier)
        {
            int echanger = 0;
            if (choix == 1)
            {
                int j1, m1, a1, h1, min1, s1;
                int j2, m2, a2, h2, min2, s2;
                sscanf(ptr->date_hr, "%d/%d/%d %d:%d:%d", &j1, &m1, &a1, &h1, &min1, &s1);
                sscanf(ptr->suivant->date_hr, "%d/%d/%d %d:%d:%d", &j2, &m2, &a2, &h2, &min2, &s2);
                long long t1 = (long long)a1 * 10000000000LL + m1 * 100000000LL + j1 * 1000000LL + h1 * 10000 + min1 * 100 + s1;
                long long t2 = (long long)a2 * 10000000000LL + m2 * 100000000LL + j2 * 1000000LL + h2 * 10000 + min2 * 100 + s2;
                if (t1 > t2) echanger = 1;
            }
            else if (choix == 2 && ptr->val_hum > ptr->suivant->val_hum)
            {
                echanger = 1;
            }
            else if (choix == 3 && ptr->val_hum < ptr->suivant->val_hum)
            {
                echanger = 1;
            }

            if (echanger)
            {
                /* Echange des donnees des noeuds */
                int tmpIdR = ptr->id_releve;
                int tmpIdC = ptr->id_capteur;
                float tmpHum = ptr->val_hum;
                char tmpDate[25];
                strcpy(tmpDate, ptr->date_hr);

                ptr->id_releve = ptr->suivant->id_releve;
                ptr->id_capteur = ptr->suivant->id_capteur;
                ptr->val_hum = ptr->suivant->val_hum;
                strcpy(ptr->date_hr, ptr->suivant->date_hr);

                ptr->suivant->id_releve = tmpIdR;
                ptr->suivant->id_capteur = tmpIdC;
                ptr->suivant->val_hum = tmpHum;
                strcpy(ptr->suivant->date_hr, tmpDate);

                permute = 1;
            }
            ptr = ptr->suivant;
        }
        dernier = ptr;
    } while (permute);

    Historique *r = *teteR;
    while (r != NULL)
    {
        printf("ID : %d | Capteur : %d | Humidite : %.2f %% | Date : %s\n",
               r->id_releve, r->id_capteur, r->val_hum, r->date_hr);
        r = r->suivant;
    }
}

void rechercherCapteurParID(int id, Capteur *teteC)
{
    Capteur *c = rechercherCapteurPtrParID(teteC, id);
    if (c != NULL)
    {
        printf(VERT "\nCapteur trouve !\n" RESET);
        printf("ID : %d | Parcelle : %d | GPS : (%.6f, %.6f) | Etat : %d\n",
               c->id_capteur, c->id_parcelle, c->latitude, c->longitude, c->etat);
    }
    else
    {
        printf(ROUGE "Capteur introuvable !\n" RESET);
    }
}

void rechercherCapteurParCoordonnees(float longitude, float latitude, Capteur *teteC)
{
    while (teteC != NULL)
    {
        if (teteC->longitude == longitude && teteC->latitude == latitude)
        {
            printf(VERT "\nCapteur trouve !\n" RESET);
            printf("ID : %d | Parcelle : %d | GPS : (%.6f, %.6f) | Etat : %d\n",
                   teteC->id_capteur, teteC->id_parcelle, teteC->latitude, teteC->longitude, teteC->etat);
            return;
        }
        teteC = teteC->suivant;
    }
    printf(ROUGE "Capteur introuvable !\n" RESET);
}

/* ==================== PERSISTANCE FICHIERS (.txt) & MEMOIRE ==================== */
void chargerDonnees(Parcelle **teteP, Capteur **teteC, Historique **teteR)
{
    FILE *fp = fopen("parcelles.txt", "r");
    if (fp != NULL)
    {
        int id;
        char nom[20];
        float seuil;
        while (fscanf(fp, "%d %19s %f", &id, nom, &seuil) == 3)
        {
            Parcelle *nouv = (Parcelle*)malloc(sizeof(Parcelle));
            nouv->id_parcelle = id;
            strcpy(nouv->nom_parcelle, nom);
            nouv->seuil_irrigation_min = seuil;
            nouv->suivant = *teteP;
            *teteP = nouv;
        }
        fclose(fp);
    }

    FILE *fc = fopen("capteurs.txt", "r");
    if (fc != NULL)
    {
        int id, idP, etat;
        float lon, lat;
        while (fscanf(fc, "%d %f %f %d %d", &id, &lon, &lat, &idP, &etat) == 5)
        {
            Capteur *nouv = (Capteur*)malloc(sizeof(Capteur));
            nouv->id_capteur = id;
            nouv->longitude = lon;
            nouv->latitude = lat;
            nouv->id_parcelle = idP;
            nouv->etat = etat;
            nouv->suivant = *teteC;
            *teteC = nouv;
        }
        fclose(fc);
    }

    FILE *fr = fopen("releves.txt", "r");
    if (fr != NULL)
    {
        int idR, idC;
        char date[15], heure[15];
        float hum;
        Historique *queue = NULL;
        while (fscanf(fr, "%d %d %14s %14s %f", &idR, &idC, date, heure, &hum) == 5)
        {
            Historique *nouv = (Historique*)malloc(sizeof(Historique));
            nouv->id_releve = idR;
            nouv->id_capteur = idC;
            sprintf(nouv->date_hr, "%s %s", date, heure);
            nouv->val_hum = hum;
            nouv->suivant = NULL;

            if (*teteR == NULL)
                *teteR = nouv;
            else
                queue->suivant = nouv;
            queue = nouv;
        }
        fclose(fr);
    }
}

void sauvegarderDonnees(Parcelle *teteP, Capteur *teteC, Historique *teteR)
{
    FILE *fp = fopen("parcelles.txt", "w");
    if (fp != NULL)
    {
        while (teteP != NULL)
        {
            fprintf(fp, "%d %s %.2f\n", teteP->id_parcelle, teteP->nom_parcelle, teteP->seuil_irrigation_min);
            teteP = teteP->suivant;
        }
        fclose(fp);
    }

    FILE *fc = fopen("capteurs.txt", "w");
    if (fc != NULL)
    {
        while (teteC != NULL)
        {
            fprintf(fc, "%d %.4f %.4f %d %d\n", teteC->id_capteur, teteC->longitude, teteC->latitude, teteC->id_parcelle, teteC->etat);
            teteC = teteC->suivant;
        }
        fclose(fc);
    }

    FILE *fr = fopen("releves.txt", "w");
    if (fr != NULL)
    {
        while (teteR != NULL)
        {
            fprintf(fr, "%d %d %s %.2f\n", teteR->id_releve, teteR->id_capteur, teteR->date_hr, teteR->val_hum);
            teteR = teteR->suivant;
        }
        fclose(fr);
    }
    printf(VERT "Sauvegarde dans les fichiers .txt terminee !\n" RESET);
}

void libererMemoire(Parcelle **teteP, Capteur **teteC, Historique **teteR)
{
    while (*teteP != NULL)
    {
        Parcelle *tmp = *teteP;
        *teteP = (*teteP)->suivant;
        free(tmp);
    }
    while (*teteC != NULL)
    {
        Capteur *tmp = *teteC;
        *teteC = (*teteC)->suivant;
        free(tmp);
    }
    while (*teteR != NULL)
    {
        Historique *tmp = *teteR;
        *teteR = (*teteR)->suivant;
        free(tmp);
    }
}

void quitter(Parcelle **teteP, Capteur **teteC, Historique **teteR)
{
    sauvegarderDonnees(*teteP, *teteC, *teteR);
    libererMemoire(teteP, teteC, teteR);
    printf(BLEU "Memoire liberee. Au revoir !\n" RESET);
}
