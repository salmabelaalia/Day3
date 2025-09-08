#include <stdio.h>

int main() {
    char chaine[100], c;
    int i = 0, count = 0;

    printf("Entrez une chaine : ");
    gets(chaine);

    printf("Entrez un caractere : ");
    scanf("%c", &c);

    while (chaine[i] != '\0') {
        if (chaine[i] == c) {
            count++;
        }
        i++;
    }

    printf("Le caractere '%c' apparait %d fois.\n", c, count);
    return 0;
}

