#include <stdio.h>

struct Point {
    int x;
    int y;
};

int main() {
    struct Point *p;
    struct Point point;

    p = &point;

    p->x = 10;
    p->y = 20;

    printf("Coordonnees du point : (%d, %d)\n", p->x, p->y);

    return 0;
}

