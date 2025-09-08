#include <stdio.h>
#include <string.h>

struct Etudiant {
    char nom[50];
    char prenom[50];
    int notes[5];
};

int main() {
    struct Etudiant e1;

    strcpy(e1.nom, "Martin");
    strcpy(e1.prenom, "Claire");
    e1.notes[0] = 12;
    e1.notes[1] = 15;
    e1.notes[2] = 18;
    e1.notes[3] = 14;
    e1.notes[4] = 16;

    printf("Etudiant : %s %s\n", e1.prenom, e1.nom);
    printf("Notes : ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", e1.notes[i]);
    }
    printf("\n");

    return 0;
}

