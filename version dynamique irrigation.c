#include "irrigation.h"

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
            if (precedent == NULL)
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
void statistiquesParCapteur(Capteur *teteC, Historique *teteR) {
    if (teteR == NULL) {
        printf(JAUNE "Aucun releve disponible !\n" RESET);
        return;
    }

    int idC;
    printf("Donner l'ID du capteur : ");
    scanf("%d", &idC);

    if (rechercherCapteurPtrParID(teteC, idC) == NULL) {
        printf(ROUGE "Capteur introuvable !\n" RESET);
        return;
    }

    float somme = 0.0f, min = 101.0f, max = -1.0f;
    int count = 0;
    Historique *r = teteR;

    while (r != NULL) {
        if (r->id_capteur == idC) {
            somme += r->val_hum;
            if (r->val_hum < min) min = r->val_hum;
            if (r->val_hum > max) max = r->val_hum;
            count++;
        }
        r = r->suivant;
    }

    if (count == 0) {
        printf(JAUNE "Aucun releve enregistre pour le capteur %d.\n" RESET, idC);
        return;
    }

    printf(BLEU "\n--- Statistiques Capteur #%d (%d releves) ---\n" RESET, idC, count);
    printf("Moyenne : %.2f %%\n", somme / count);
    printf("Minimum : %.2f %%\n", min);
    printf("Maximum : %.2f %%\n", max);
}
void statistiquesParParcelle(Parcelle *teteP, Capteur *teteC, Historique *teteR) {
    if (teteR == NULL) {
        printf(JAUNE "Aucun releve disponible !\n" RESET);
        return;
    }

    int idP;
    printf("Donner l'ID de la parcelle : ");
    scanf("%d", &idP);

    Parcelle *p = rechercherParcelleParID(teteP, idP);
    if (p == NULL) {
        printf(ROUGE "Parcelle introuvable !\n" RESET);
        return;
    }

    float somme = 0.0f, min = 101.0f, max = -1.0f;
    int count = 0;
    Historique *r = teteR;

    while (r != NULL) {
        Capteur *c = rechercherCapteurPtrParID(teteC, r->id_capteur);
        if (c != NULL && c->id_parcelle == idP) {
            somme += r->val_hum;
            if (r->val_hum < min) min = r->val_hum;
            if (r->val_hum > max) max = r->val_hum;
            count++;
        }
        r = r->suivant;
    }

    if (count == 0) {
        printf(JAUNE "Aucun releve enregistre pour la parcelle %s (ID %d).\n" RESET, p->nom_parcelle, idP);
        return;
    }

    printf(BLEU "\n--- Statistiques Parcelle %s (ID %d | %d releves) ---\n" RESET, p->nom_parcelle, idP, count);
    printf("Moyenne : %.2f %%\n", somme / count);
    printf("Minimum : %.2f %%\n", min);
    printf("Maximum : %.2f %%\n", max);
}

void statistiquesAvancees(Parcelle *teteP, Capteur *teteC, Historique *teteR)
{
    if (teteR == NULL)
    {
        printf(JAUNE "Aucun releve disponible !\n" RESET);
        return;
    }

    int choix;
    printf("\n1. Statistiques globales\n");
    printf("2. Statistiques par capteur\n");
    printf("3. Statistiques par parcelle\n");
    printf("Votre choix : ");
    scanf("%d", choix);
    switch (choix) {
        case 1:
            statistiquesParCapteur(teteC, teteR);
            break;
        case 2:
            statistiquesParParcelle(teteP, teteC, teteR);
            break;
        default:
            printf(ROUGE "Choix invalide !\n" RESET);
            break;
    }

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
                        break;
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

    if (prioritaire==0)
        printf(VERT "Aucune parcelle prioritaire.\n" RESET);
}

void echangerReleves(Historique *a, Historique *b) {
    int tmpIdR = a->id_releve;
    int tmpIdC = a->id_capteur;
    float tmpHum = a->val_hum;
    char tmpDate[25];
    strcpy(tmpDate, a->date_hr);

    a->id_releve = b->id_releve;
    a->id_capteur = b->id_capteur;
    a->val_hum = b->val_hum;
    strcpy(a->date_hr, b->date_hr);

    b->id_releve = tmpIdR;
    b->id_capteur = tmpIdC;
    b->val_hum = tmpHum;
    strcpy(b->date_hr, tmpDate);
}

long long dateEnTimestamp(const char *date_hr) {
    int j, m, a, h, min, s;
    sscanf(date_hr, "%d/%d/%d %d:%d:%d", &j, &m, &a, &h, &min, &s);
    return (long long)a * 10000000000LL + m * 100000000LL + j * 1000000LL + h * 10000 + min * 100 + s;
}

void trierRelevesParDate(Historique *teteR) {
    if (teteR == NULL || teteR->suivant == NULL) return;
    int permute;
    Historique *ptr;
    Historique *dernier = NULL;

    do {
        permute = 0;
        ptr = teteR;
        while (ptr->suivant != dernier) {
            if (dateEnTimestamp(ptr->date_hr) > dateEnTimestamp(ptr->suivant->date_hr)) {
                echangerReleves(ptr, ptr->suivant);
                permute = 1;
            }
            ptr = ptr->suivant;
        }
        dernier = ptr;
    } while (permute);
}

void trierRelevesParTauxCroissant(Historique *teteR) {
    if (teteR == NULL || teteR->suivant == NULL) return;
    int permute;
    Historique *ptr;
    Historique *dernier = NULL;

    do {
        permute = 0;
        ptr = teteR;
        while (ptr->suivant != dernier) {
            if (ptr->val_hum > ptr->suivant->val_hum) {
                echangerReleves(ptr, ptr->suivant);
                permute = 1;
            }
            ptr = ptr->suivant;
        }
        dernier = ptr;
    } while (permute);
}

void trierRelevesParTauxDecroissant(Historique *teteR) {
    if (teteR == NULL || teteR->suivant == NULL) return;
    int permute;
    Historique *ptr;
    Historique *dernier = NULL;

    do {
        permute = 0;
        ptr = teteR;
        while (ptr->suivant != dernier) {
               if (dateEnTimestamp(ptr->date_hr) < dateEnTimestamp(ptr->suivant->date_hr)) */
            if (ptr->val_hum < ptr->suivant->val_hum) {
                echangerReleves(ptr, ptr->suivant);
                permute = 1;
            }
            ptr = ptr->suivant;
        }
        dernier = ptr;
    } while (permute);
}

void trierReleves(Historique **teteR) {
    if (*teteR == NULL || (*teteR)->suivant == NULL) {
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

    switch (choix) {
        case 1:
            trierRelevesParDate(*teteR);
            break;
        case 2:
            trierRelevesParTauxCroissant(*teteR);
            break;
        case 3:
            trierRelevesParTauxDecroissant(*teteR);
            break;
        default:
            printf(ROUGE "Choix invalide !\n" RESET);
            return;
    }

    Historique *r = *teteR;
    while (r != NULL) {
        printf("ID : %d | Capteur : %d | Humidite : %.2f %% | Date : %s\n",
               r->id_releve, r->id_capteur, r->val_hum, r->date_hr);
        r = r->suivant;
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
