#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "triplets.h"

triplet *new_triplet(int i, int j, int poids)
{
    triplet *t = malloc(sizeof(*t));
    t->i = i;
    t->j = j;
    t->poids = poids;
    return t;
}

grapheT *new_grapheT(int n)
{
    grapheT *grph = malloc(sizeof(*grph));
    grph->nbs = n;
    grph->nba = 0;
    grph->aretes = NULL;
    return grph;
}

void delete_grapheT(grapheT *grph)
{
    free(grph->aretes);
    free(grph);
}

void add_edge_weightT(grapheT *grph, int i, int j, int weight)
{
    grph->aretes = realloc(grph->aretes, (grph->nba + 1) * sizeof(triplet));
    grph->aretes[grph->nba].i = i;
    grph->aretes[grph->nba].j = j;
    grph->aretes[grph->nba].poids = weight;
    grph->nba++;
}

int is_edge_in_grapheT(grapheT *grph, int i, int j)
{
    for (int k = 0; k < grph->nba; k++)
    {
        if (grph->aretes[k].i == i && grph->aretes[k].j == j)
            return 1;
    }
    return 0;
}
