#include<stdio.h>

void echange(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void triSelection(int *tab, int taille)
{
    for (int i = 0; i < taille - 1; i++)
    {
        int min = i;
        for (int j = i + 1; j < taille ; j++)
        {
            if (tab[j] < tab[min])
            {
                min = j;
            }
        }
        echange(&tab[min], &tab[i]);
    }
}

void affichage(int *T, int taille)
{
    for (int i = 0; i < taille - 1; i++)
        printf("%d ", T[i]);

    printf("\n");
}

int main()
{
    int taille = 6;
    int T[] = {20, 12, 10, 35, 25, 0};

    triSelection(T, taille);

    printf("Tableau trie :\n");
    affichage(T, taille);

    return 0;
}

