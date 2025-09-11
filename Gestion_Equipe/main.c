#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* Couleurs demandees */
#define ROUGE "\e[1;31m"
#define VERT "\e[1;32m"
#define YEL "\e[1;33m"
#define JAUNE "\e[0;33m"
#define BLUE "\e[1;34m"
#define MAGENTA "\e[1;35m"
#define CIEL "\e[1;36m"
#define BLANC "\e[1;37m"
#define reset "\e[0m"


typedef enum { gardien, defenseur, milieu, attaquant } Poste;
typedef enum { titulaire, remplacant } Statut;

typedef struct
{
    int jour;
    int mois;
    int annee;
} Date;

typedef struct
{
    char id[10];
    char nom[50];
    char prenom[50];
    int numeroMaillot;
    Poste poste;
    int age;
    int buts;
    Date dateInscription;
    Statut statut;
} Joueur;


// Ajouter un joueur

// Generer un id
void genererID(char *id, int taille)
{
    char caracteres[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int n = sizeof(caracteres) - 1;

    for (int i = 0; i < taille - 1; i++)
    {
        id[i] = caracteres[rand() % n];
    }
    id[taille-1] = '\0';
}


int validerNom(char *chaine)
{
    for (int i = 0; chaine[i]; i++)
    {
        if (isdigit(chaine[i]))
            return 0;
    }
    return 1;
}


int validerDate(int jour, int mois, int annee)
{
    if (annee < 1960 || annee > 2025)
        return 0;
    if (mois < 1 || mois > 12)
        return 0;
    if (jour < 1 || jour > 31)
        return 0;

    return 1;
}


int ajouterUn(Joueur *equipe, int n, int capacite, int *idSuivant)
{
    if (n >= capacite)
    {
        printf("Equipe pleine\n");
        return n;
    }


    Joueur j;
    genererID(j.id, sizeof(j.id));

    do
    {
        printf("Nom: ");
        scanf("%s", j.nom);
        if (!validerNom(j.nom))
        {
            printf("Nom invalide (pas de chiffres autorises)\n");
        }
    }
    while (!validerNom(j.nom));

    do
    {
        printf("Prenom: ");
        scanf("%s", j.prenom);
        if (!validerNom(j.prenom))
        {
            printf("Prenom invalide (pas de chiffres autorises)\n");
        }
    }
    while (!validerNom(j.prenom));

    printf("Numero de maillot: ");
    scanf("%d", &j.numeroMaillot);

    int poste;
    printf("Poste (0=gardien 1=defenseur 2=milieu 3=attaquant): ");
    scanf("%d", &poste);
    j.poste = (Poste)poste;

    printf("Age: ");
    do
    {
        printf("Age (17-45): ");
        scanf("%d", &j.age);
        if (j.age < 17 || j.age > 45)
        {
            printf("Age invalide, reessayez.\n");
        }
    }
    while (j.age < 17 || j.age > 45);

    do
    {
        printf("Nombre de buts: ");
        scanf("%d", &j.buts);
        if(j.buts < 0)
        {
            printf("Le nombre de buts ne peut pas etre negatif, reessayez.\n");
        }
    }
    while(j.buts < 0);


    int statut;
    printf("Statut (0=titulaire 1=remplacant): ");
    scanf("%d", &statut);
    j.statut = (Statut)statut;

    do
    {
        printf("Date (jj mm aaaa) : ");
        scanf("%d %d %d", &j.dateInscription.jour, &j.dateInscription.mois, &j.dateInscription.annee);
        if (!validerDate(j.dateInscription.jour, j.dateInscription.mois, j.dateInscription.annee))
            printf("Date invalide, reessayez.\n");
    }
    while (!validerDate(j.dateInscription.jour, j.dateInscription.mois, j.dateInscription.annee));


    equipe[n++] = j;

    sauvegarderDansFichier(equipe, n);
    printf("Joueur ajoute avec succes (ID=%s)\n", j.id);

    return n;
}

int ajouterPlusieurs(Joueur *equipe, int n, int capacite, int *idSuivant)
{
    int nb;

    printf("Combien de joueurs ajouter ? ");
    scanf("%d", &nb);

    for (int i = 0; i < nb; i++)
    {
        printf("\n--- Ajout joueur %d ---\n", i+1);
        n = ajouterUn(equipe, n, capacite, idSuivant);
    }
    return n;
}


int ajouterJoueur(Joueur *equipe, int n, int capacite, int *idSuivant)
{
    int choix;
    printf("\n--- Menu Ajouter ---\n");
    printf("1. Ajouter un joueur\n");
    printf("2. Ajouter plusieurs joueurs\n");
    printf("0. Retour\n");
    printf("Votre choix: ");
    scanf("%d", &choix);

    switch (choix)
    {
    case 1:
        n = ajouterUn(equipe, n, capacite, idSuivant);
        break;
    case 2:
        n = ajouterPlusieurs(equipe, n, capacite, idSuivant);
        break;
    case 0:
        break;
    default:
        printf("Choix invalide\n");
    }
    return n;
}


// Afficher un joueur

// Trier par nom
void trierParNom(Joueur *equipe, int nbJoueurs)
{
    for (int i = 0; i < nbJoueurs - 1; i++)
    {
        for (int j = 0; j < nbJoueurs - i - 1; j++)
        {
            if (strcmp(equipe[j].nom, equipe[j + 1].nom) > 0)
            {
                Joueur tmp = equipe[j];
                equipe[j] = equipe[j + 1];
                equipe[j + 1] = tmp;
            }
        }
    }
}

// Trier par age
void trierParAge(Joueur *equipe, int nbJoueurs)
{
    for (int i = 0; i < nbJoueurs - 1; i++)
    {
        for (int j = 0; j < nbJoueurs - i - 1; j++)
        {
            if (equipe[j].age > equipe[j + 1].age)
            {
                Joueur tmp = equipe[j];
                equipe[j] = equipe[j + 1];
                equipe[j + 1] = tmp;
            }
        }
    }
}

// Afficher un joueur
void afficherUn(Joueur j)
{
    char *posteStr[] = {"Gardien", "Defenseur", "Milieu", "Attaquant"};
    char *statutStr[] = {"Titulaire", "Remplacant"};

    printf("ID:%s | %s %s | Maillot:%d | Poste:%s | Age:%d | Buts:%d | Date:%02d/%02d/%04d | Statut:%s",
           j.id, j.nom, j.prenom, j.numeroMaillot, posteStr[j.poste], j.age, j.buts,
           j.dateInscription.jour, j.dateInscription.mois, j.dateInscription.annee,
           statutStr[j.statut]);

    if (j.buts >= 10)
        printf(BLUE " | Star de l'equipe" reset);

    printf("\n");
}

// Afficher par poste
void afficherParPoste(Joueur *equipe, int nbJoueurs)
{
    int posteChoisi;
    printf("Poste a afficher (0=Gardien, 1=Defenseur, 2=Milieu, 3=Attaquant) : ");
    scanf("%d", &posteChoisi);

    if (posteChoisi < 0 || posteChoisi > 3)
    {
        printf("Poste invalide.\n");
        return;
    }

    int trouve = 0;
    for (int i = 0; i < nbJoueurs; i++)
    {
        if (equipe[i].poste == posteChoisi)
        {
            afficherUn(equipe[i]);
            trouve = 1;
        }
    }
    if (!trouve)
        printf("Aucun joueur trouve pour ce poste.\n");
}

// Afficher tous les joueurs
void afficherTous(Joueur *equipe, int nbJoueurs)
{
    if (nbJoueurs == 0)
    {
        printf("Aucun joueur.\n");
        return;
    }
    for (int i = 0; i < nbJoueurs; i++)
        afficherUn(equipe[i]);
}


void afficherJoueur(Joueur *equipe, int nbJoueurs)
{
    int choix;
    do
    {
        printf("\n--- Menu Afficher ---\n");
        printf("1. Afficher tous les joueurs\n");
        printf("2. Trier par nom\n");
        printf("3. Trier par age\n");
        printf("4. Afficher par poste\n");
        printf("0. Retour\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1:
            afficherTous(equipe, nbJoueurs);
            break;
        case 2:
            trierParNom(equipe, nbJoueurs);
            afficherTous(equipe, nbJoueurs);
            break;
        case 3:
            trierParAge(equipe, nbJoueurs);
            afficherTous(equipe, nbJoueurs);
            break;
        case 4:
            afficherParPoste(equipe, nbJoueurs);
            break;
        case 0:
            printf("Retour au menu principal.\n");
            break;
        default:
            printf("Choix invalide.\n");
        }
    }
    while (choix != 0);
}


// Rechercher un joueur par ID
int rechercherParID(Joueur *equipe, int nbJoueurs, char *id)
{
    for (int i = 0; i < nbJoueurs; i++)
    {
        if (strcmp(equipe[i].id, id) == 0)
            return i;
    }
    return -1;
}


// Rechercher un joueur par nom
int rechercherParNom(Joueur *equipe, int nbJoueurs, char *nom)
{
    for (int i = 0; i < nbJoueurs; i++)
    {
        if (strcmp(equipe[i].nom, nom) == 0)
            return i;
    }
    return -1;
}


// Fonction principale de la recherche
void rechercherJoueur(Joueur *equipe, int nbJoueurs)
{
    int choix;
    do
    {
        printf("\n--- Rechercher Joueur ---\n");
        printf("1. Par ID\n");
        printf("2. Par Nom\n");
        printf("0. Retour\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        int idx;
        char buffer[50];

        switch(choix)
        {
        case 1:
            printf("Saisir l'ID: ");
            scanf("%s", buffer);
            idx = rechercherParID(equipe, nbJoueurs, buffer);
            if(idx != -1)
                afficherUn(equipe[idx]);
            else
                printf("Joueur non trouve.\n");
            break;
        case 2:
            printf("Saisir le Nom: ");
            scanf("%s", buffer);
            idx = rechercherParNom(equipe, nbJoueurs, buffer);
            if(idx != -1)
                afficherUn(equipe[idx]);
            else
                printf("Joueur non trouve.\n");
            break;
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    }
    while(choix != 0);
}


void rechercherParCriteres(Joueur *equipe, int nbJoueurs)
{
    int choix;
    do
    {
        printf("\n--- Rechercher par critere ---\n");
        printf("1. Par tranche d'age\n");
        printf("2. Par nombre minimum de buts\n");
        printf("0. Retour\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch(choix)
        {
        case 1:
        {
            int minAge, maxAge;
            printf("Age minimum: ");
            scanf("%d", &minAge);
            printf("Age maximum: ");
            scanf("%d", &maxAge);
            int trouve = 0;
            for(int i = 0; i < nbJoueurs; i++)
                if(equipe[i].age >= minAge && equipe[i].age <= maxAge)
                {
                    afficherUn(equipe[i]);
                    trouve = 1;
                }
            if(!trouve) printf("Aucun joueur dans cette tranche d'age.\n");
            break;
        }
        case 2:
        {
            int minButs;
            printf("Nombre minimum de buts: ");
            scanf("%d", &minButs);

            int trouve = 0;
            for(int i = 0; i < nbJoueurs; i++)
                if(equipe[i].buts >= minButs)
                {
                    afficherUn(equipe[i]);
                    trouve = 1;
                }
            if(!trouve) printf("Aucun joueur n'a ce nombre de buts ou plus.\n");
            break;
        }
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    }
    while(choix != 0);
}


// Modifier un joueur
void modifierJoueur(Joueur *equipe, int nbJoueurs)
{

    char id[10];
    printf("Saisir l'ID du joueur a modifier: ");
    scanf("%s", id);

    int idx = rechercherParID(equipe, nbJoueurs, id);
    if (idx == -1)
    {
        printf("Joueur non trouve.\n");
        return;
    }

    int choix;
    do
    {
        printf("\n--- Modifier Joueur %s %s ---\n", equipe[idx].nom, equipe[idx].prenom);
        printf("1. Modifier le poste\n");
        printf("2. Modifier l'age\n");
        printf("3. Modifier le nombre de buts\n");
        printf("0. Retour\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch(choix)
        {
        case 1:
        {
            int poste;
            printf("Nouveau poste (0=gardien 1=defenseur 2=milieu 3=attaquant): ");
            scanf("%d", &poste);
            equipe[idx].poste = (Poste)poste;
            break;
        }
        case 2:
        {
            int age;
            do
            {
                printf("Nouvel age (17-45): ");
                scanf("%d", &age);
                if(age < 17 || age > 45)
                    printf("Age invalide.\n");
            }
            while(age < 17 || age > 45);
            equipe[idx].age = age;
            break;
        }
        case 3:
        {
            int buts;
            do
            {
                printf("Nombre de buts: ");
                scanf("%d", &buts);
                if(buts < 0)
                    printf("Le nombre de buts ne peut pas être négatif.\n");
            }
            while(buts < 0);
            equipe[idx].buts = buts;
            break;
        }
        case 0:
            break;
        default:
            printf("Choix invalide.\n");
        }
    }
    while(choix != 0);
}


// Supprimer un joueur par ID
int supprimerJoueur(Joueur *equipe, int nbJoueurs)
{

    char id[10];

    printf("Saisir l'ID du joueur a supprimer: ");
    scanf("%s", id);

    int idx = rechercherParID(equipe, nbJoueurs, id);
    if (idx == -1)
    {
        printf("Joueur non trouve.\n");
        return nbJoueurs;
    }

    for (int i = idx; i < nbJoueurs - 1; i++)
    {
        equipe[i] = equipe[i + 1];
    }
    printf("Joueur supprime.\n");
    return nbJoueurs - 1;
}


void statistiquesEquipe(Joueur *equipe, int nbJoueurs)
{
    if (nbJoueurs == 0)
    {
        printf("Aucun joueur dans l'equipe.\n");
        return;
    }

    int choix;
    do
    {
        printf("\n--- Statistiques d'equipe ---\n");
        printf("1. Nombre total de joueurs\n");
        printf("2. Age moyen des joueurs\n");
        printf("3. Joueurs ayant marque plus de X buts\n");
        printf("4. Meilleur buteur\n");
        printf("5. Joueur le plus jeune et le plus age\n");
        printf("0. Retour\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch(choix)
        {
        case 1:
            printf("Nombre total de joueurs: %d\n", nbJoueurs);
            break;

        case 2:
        {
            int sommeAges = 0;
            for(int i = 0; i < nbJoueurs; i++)
                sommeAges += equipe[i].age;
            printf("Age moyen des joueurs: %.2f\n", (float)sommeAges / nbJoueurs);
            break;
        }

        case 3:
        {
            int x;
            printf("Afficher les joueurs ayant marque plus de X buts, X = ");
            scanf("%d", &x);

            int trouve = 0;
            for(int i = 0; i < nbJoueurs; i++)
            {
                if(equipe[i].buts > x)
                {
                    afficherUn(equipe[i]);
                    trouve = 1;
                }
            }
            if(!trouve)
                printf("Aucun joueur n'a marque plus de %d buts.\n", x);
            break;
        }

        case 4:
        {
            int maxButs = equipe[0].buts;
            for(int i = 1; i < nbJoueurs; i++)
                if(equipe[i].buts > maxButs)
                    maxButs = equipe[i].buts;

            printf("Meilleur(s) buteur(s) avec %d buts:\n", maxButs);
            for(int i = 0; i < nbJoueurs; i++)
                if(equipe[i].buts == maxButs)
                    afficherUn(equipe[i]);
            break;
        }

        case 5:
        {
            int idxJeune = 0, idxVieux = 0;
            for(int i = 1; i < nbJoueurs; i++)
            {
                if(equipe[i].age < equipe[idxJeune].age) idxJeune = i;
                if(equipe[i].age > equipe[idxVieux].age) idxVieux = i;
            }
            printf("Joueur le plus jeune:\n");
            afficherUn(equipe[idxJeune]);
            printf("Joueur le plus age:\n");
            afficherUn(equipe[idxVieux]);
            break;
        }

        case 0:
            break;

        default:
            printf("Choix invalide.\n");
        }

    }
    while(choix != 0);
}


int chargerDepuisFichier(Joueur *equipe, int capacite)
{
    FILE *f = fopen("joueurs.txt", "r");

    if (!f) return 0;

    int n = 0;
    while (n < capacite && fscanf(f, "%s %s %s %d %d %d %d %d %d %d %d",
                                  equipe[n].id, equipe[n].nom, equipe[n].prenom, &equipe[n].numeroMaillot,
                                  (int*)&equipe[n].poste, &equipe[n].age, &equipe[n].buts, &equipe[n].dateInscription.jour,
                                  &equipe[n].dateInscription.mois, &equipe[n].dateInscription.annee, (int*)&equipe[n].statut) == 11)
    {
        n++;
    }
    fclose(f);
    return n;
}

void sauvegarderDansFichier(Joueur *equipe, int n)
{
    FILE *f = fopen("joueurs.txt", "w");

    if (!f)
    {
        printf("Erreur ouverture fichier\n");
        return;
    }

    for (int i = 0; i < n; i++)
    {
        fprintf(f, "%s %s %s %d %d %d %d %d %d %d %d\n", equipe[i].id, equipe[i].nom,
                equipe[i].prenom, equipe[i].numeroMaillot, equipe[i].poste, equipe[i].age,
                equipe[i].buts, equipe[i].dateInscription.jour, equipe[i].dateInscription.mois,
                equipe[i].dateInscription.annee, equipe[i].statut);
    }
    fclose(f);
}


int main()
{
    srand(time(NULL));
    int capacite = 50;
    Joueur *equipe = malloc(capacite * sizeof(Joueur));

    if (!equipe)
    {
        printf("Erreur memoire\n");
        return 1;
    }

    int idSuivant = 1;
    int n = chargerDepuisFichier(equipe, capacite);
    if (n > 0)
        idSuivant = equipe[n-1].id + 1;
    int choix;

    do
    {
        printf(BLUE "   \t\t\t\t       Menu de gestion d'une equipe                               \n" reset);
        printf(BLUE " \t\t\t\t===========================================\n" reset);
        printf(YEL "       1. Ajouter un joueur             " reset);
        printf(MAGENTA "       2. Afficher les joueurs          " reset);
        printf(VERT "       3. Modifier un joueur            " reset);
        printf(ROUGE "       4. Supprimer un joueur           " reset);
        printf(JAUNE "    5. Rechercher un joueur          " reset);
        printf(CIEL "       6. Statistiques d'equipe         " reset);
        printf(BLANC "       \t\t\t\t\t 0. Quitter                       " reset);

        printf("\n\n");
        printf("Quel est votre choix ?: ");
        scanf("%d", &choix);

        switch(choix)
        {
        case 1:
            n = ajouterJoueur(equipe, n, capacite, &idSuivant);
            break;
        case 2:
            afficherJoueur(equipe, n);
            break;
        case 3:
            modifierJoueur(equipe, n);
            break;
        case 4:
            n = supprimerJoueur(equipe, n);
            break;
        case 5:
            rechercherParCriteres(equipe, n);
            break;
        case 6:
            statistiquesEquipe(equipe, n);
            break;
        case 0:
            printf("Au revoir\n");
            break;
        default:
            printf("Choix invalide !\n");
        }

    }
    while(choix != 0);

    free(equipe);

    return 0;
}
