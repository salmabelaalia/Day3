#include <stdio.h>

int main() {
    char chaine[100];
    int i = 0;

    printf("Entrez une chaine : ");
    gets(chaine);

    while (chaine[i] != '\0') {
        if (chaine[i] >= 'A' && chaine[i] <= 'Z') {
            chaine[i] = chaine[i] + 32;
        }
        i++;
    }

    printf("Minuscules : %s", chaine);
    return 0;
}

