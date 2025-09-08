#include <stdio.h>

struct Rectangle {
    float longueur;
    float largeur;
};

void calculAire(struct Rectangle r) {
    float aire = r.longueur * r.largeur;
    printf("Aire du rectangle : %.2f\n", aire);
}

int main() {
    struct Rectangle rect = {5.0, 3.0};
    calculAire(rect);
    return 0;
}

