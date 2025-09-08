#include <stdio.h>

int main() {
    char chaine[100], res[100];
    int i = 0, j = 0;

    printf("Entrez une chaine : ");
    gets(chaine);

    while (chaine[i] != '\0') {
        if (chaine[i] != ' ') {
            res[j] = chaine[i];
            j++;
        }
        i++;
    }
    res[j] = '\0';

    printf("Sans espaces : %s\n", res);
    return 0;
}

