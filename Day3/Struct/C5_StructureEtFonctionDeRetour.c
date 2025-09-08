#include <stdio.h>
#include <string.h>

typedef struct Livre {
    char titre[100];
    char auteur[50];
    int annee;
};

struct Livre creerLivre(char *titre, char *auteur, int annee) {
    Livre l;
    strcpy(l.titre, titre);
    strcpy(l.auteur, auteur);
    l.annee = annee;
    return l;
}

int main() {
    Livre livre1 = creerLivre("Le Petit Prince", "Antoine de Saint-Exupéry", 1943);

    printf("Titre : %s\n", livre1.titre);
    printf("Auteur : %s\n", livre1.auteur);
    printf("Annee : %d\n", livre1.annee);

    return 0;
}

