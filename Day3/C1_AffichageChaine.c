#include <stdio.h>

int main() {
    char chaine[100];

    printf("Entrez une chaine : ");
    gets(chaine); // lire une ligne

    printf("Vous avez saisi : %s", chaine);
    return 0;
}
