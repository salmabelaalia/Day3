#include <stdio.h>
#include <string.h>

#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define CYAN    "\033[1;36m"

typedef struct
{
    char nom[10];
    char telephone[14];
    char adresse[30];
} Contact;

int nbContacts = 0;
Contact tabContact[15];

void ajouterContact()
{
    if (nbContacts >= 15) {
        printf("Carnet plein !\n");
        return;
    }

    Contact c;
    printf("Nom : ");
    scanf(" %[^\n]", c.nom);
    printf("Telephone : ");
    scanf(" %[^\n]", c.telephone);
    printf("E-mail : ");
    scanf(" %[^\n]", c.adresse);

    tabContact[nbContacts++] = c;
    printf("Contact ajoute avec succes !\n");
}

void afficherContact()
{
    if (nbContacts == 0)
    {
        printf("Aucun contact a afficher.\n");
        return;
    }

    printf("\n--- Liste des Contacts ---\n");
    for (int i = 0; i < nbContacts; i++)
    {
        printf("Contact %d : (Nom : %s | Numero : %s | Adresse : %s)\n",
               i+1, tabContact[i].nom, tabContact[i].telephone, tabContact[i].adresse);
    }
}

int rechercherContact(char *nom)
{
    for (int i = 0; i < nbContacts; i++)
    {
        if (strcmp(tabContact[i].nom, nom) == 0)
        {
            return i;
        }
    }
    return -1;
}

void modifierContact()
{
    char nom[10];
    printf("Entrez le nom du contact a modifier : ");
    scanf(" %[^\n]", nom);

    int index = rechercherContact(nom);
    if (index == -1)
    {
        printf("Contact non trouve.\n");
        return;
    }

    printf("Nouveau telephone : ");
    scanf(" %[^\n]", tabContact[index].telephone);
    printf("Nouvel email : ");
    scanf(" %[^\n]", tabContact[index].adresse);

    printf("Contact modifie avec succes !\n");
}

void supprimerContact()
{
    char nom[10];
    printf("Entrez le nom du contact a supprimer : ");
    scanf(" %[^\n]", nom);

    int index = rechercherContact(nom);
    if (index == -1)
    {
        printf("Contact non trouve.\n");
        return;
    }

    for (int i = index; i < nbContacts - 1; i++)
    {
        tabContact[i] = tabContact[i+1];
    }

    nbContacts--;
    printf("Contact supprime avec succes !\n");
}

int main()
{
    int choix;

    do
    {
        printf("\n" BLUE "--- Systeme de Gestion de Contacts ---\n" RESET);
        printf("1. " CYAN "Ajouter un contact\n" RESET);
        printf("2. " CYAN "Afficher tous les contacts\n" RESET);
        printf("3. " CYAN "Rechercher un contact\n" RESET);
        printf("4. " CYAN "Modifier un contact\n" RESET);
        printf("5. " CYAN "Supprimer un contact\n" RESET);
        printf("0. " RED "Quitter\n" RESET);
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
        case 1: ajouterContact(); break;
        case 2: afficherContact(); break;
        case 3: {
            char nom[10];
            printf("Nom du contact a rechercher : ");
            scanf(" %[^\n]", nom);
            int index = rechercherContact(nom);
            if (index != -1)
            {
                printf("Contact trouve : Nom: %s | Telephone: %s | Email: %s\n",
                       tabContact[index].nom, tabContact[index].telephone, tabContact[index].adresse);
            }
            else
            {
                printf("Contact non trouve.\n");
            }
            break;
        }
        case 4: modifierContact(); break;
        case 5: supprimerContact(); break;
        case 0: printf("Au revoir !\n"); break;
        default: printf("Choix invalide, reessayez.\n");
        }
    }
    while (choix != 0);

    return 0;
}
