#include<stdio.h>

typedef struct {
    char nom[10];
    char telephone[14];
    char adresse[30]
};

int modifierContact() {
}

int main() {

    return 0;
}

#include <stdio.h>
#include <string.h>
#include <ctype.h>  // pour tolower()

// fonction qui convertit une chaîne en minuscules
void toLowerStr(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}
