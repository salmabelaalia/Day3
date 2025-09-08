#include <stdio.h>
#include <string.h>   // strstr est dans cette bibliothèque

int main() {
    char texte[200], sous[50];

    printf("Entrez la chaine principale : ");
    fgets(texte, sizeof(texte), stdin);

    printf("Entrez la sous-chaine : ");
    fgets(sous, sizeof(sous), stdin);

    // Supprimer le \n que fgets ajoute parfois
    texte[strcspn(texte, "\n")] = '\0';
    sous[strcspn(sous, "\n")] = '\0';

    if (strstr(texte, sous) != NULL) {
        printf("Sous-chaine trouvee !\n");
    } else {
        printf("Sous-chaine non trouvee.\n");
    }

    return 0;
}
