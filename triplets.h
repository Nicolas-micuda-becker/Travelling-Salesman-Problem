#ifndef TRIPLETS_H
#define TRIPLETS_H

#include <stdio.h>
#include <stdlib.h>

#define INF 9999

typedef struct triplet
{
    int i;
    int j;
    int poids;
} triplet;

typedef struct grapheT
{
    int nbs;
    int nba;
    triplet *aretes;
} grapheT;

triplet *new_triplet(int i, int j, int poids);
grapheT *new_grapheT(int n);
void delete_grapheT(grapheT *grph);
void add_edge_weightT(grapheT *grph, int i, int j, int weight);
int is_edge_in_grapheT(grapheT *grph, int i, int j);
int minDistance(grapheT *grph, int dist[], int access[]);

#endif