#include <stdio.h>

int main() {
    char chaine[100];
    int i = 0;

    printf("Entrez une chaine : ");
    gets(chaine);

    while (chaine[i] != '\0') {
        if (chaine[i] >= 'a' && chaine[i] <= 'z') {
            chaine[i] = chaine[i] - 32;
        }
        i++;
    }

    printf("Majuscules : %s", chaine);
    return 0;
}

