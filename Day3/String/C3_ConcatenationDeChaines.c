#include <stdio.h>

int main() {
    char ch1[100], ch2[100], res[200];
    int i = 0, j = 0;

    printf("Entrez la premiere chaine : ");
    gets(ch1);
    printf("Entrez la deuxieme chaine : ");
    fgets(ch2);

    // Copier ch1 dans res
    while (ch1[i] != '\0') {
        res[i] = ch1[i];
        i++;
    }
    // Ajouter ch2
    while (ch2[j] != '\0') {
        res[i++] = ch2[j++];
    }
    res[i] = '\0';

    printf("Chaine concatenee : %s\n", res);
    return 0;
}

