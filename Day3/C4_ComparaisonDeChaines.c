#include <stdio.h>

int main() {
    char ch1[100], ch2[100];
    int i = 0, egales = 1;

    printf("Entrez la premiere chaine : ");
    gets(ch1);
    printf("Entrez la deuxieme chaine : ");
    gets(ch2);

    while (ch1[i] != '\0' && ch2[i] != '\0') {
        if (ch1[i] != ch2[i]) {
            egales = 0;
            break;
        }
        i++;
    }

    if (egales)
        printf("Les chaines sont egales.\n");
    else
        printf("Les chaines sont differentes.\n");

    return 0;
}

