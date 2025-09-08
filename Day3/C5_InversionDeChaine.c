#include <stdio.h>

int main() {
    char chaine[100];
    int i = 0, j;

    printf("Entrez une chaine : ");
    gets(chaine);

    while (chaine[i] != '\0') i++;
    j = i - 2; // ignorer '\n'

    printf("Chaine inversee : ");
    while (j >= 0) {
        printf("%c", chaine[j]);
        j--;
    }
    printf("\n");

    return 0;
}

