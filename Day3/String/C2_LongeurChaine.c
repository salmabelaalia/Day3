#include <stdio.h>

int main() {
    char chaine[100];
    int i = 0;

    printf("Entrez une chaine : ");
    gets(chaine);

    while (chaine[i] != '\0') {
        i++;
    }

    // Ou on utilise strlen
    printf("Longueur de la chaine = %d\n", i - 1); // -1 pour ignorer '\n'
    return 0;
}

