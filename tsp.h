#ifndef TSP_H
#define TSP_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "triplets.h"

#define INF 9999

typedef struct grapheM
{
    int vertices;
    int **adj;
} grapheM;

typedef struct
{
    int *sommets;
    int taille;
    int cout_total;
} Circuit;

typedef struct
{
    int sommet;
    int distance;
} Voisin;

typedef struct
{
    int sommet;
    int distance;
} VoisinT;

typedef struct
{
    int i;
    int j;
    int gain;
    int type;
    int config;
} Mouvement;

grapheM *lire_fichier_tsp(const char *filename);
void free_grapheM(grapheM *grph);
void afficher_grapheM(grapheM *grph);

grapheT *grapheM_vers_triplets(grapheM *grph);

int est_connexe_mat(grapheM *grph);
int est_connexe_triplets(grapheT *grph);
int est_graphe_complet_mat(grapheM *grph);

Circuit *new_circuit(int taille);
void free_circuit(Circuit *circuit);
void afficher_circuit(Circuit *circuit);
Circuit *generer_circuit_aleatoire(int n);
Circuit *generer_circuit_dfs(grapheM *grph);
int verifier_validite_circuit(Circuit *circuit);
int calculer_cout_circuit_mat(Circuit *circuit, grapheM *grph);
int calculer_cout_circuit_triplets(Circuit *circuit, grapheT *grph);

void inverser_segment(Circuit *circuit, int i, int j);
int heuristique_2opt_mat(Circuit *circuit, grapheM *grph);
int heuristique_2opt_triplets(Circuit *circuit, grapheT *grph);

int heuristique_lin_kernighan_mat(Circuit *circuit, grapheM *grph, int k_max);
int heuristique_lin_kernighan_triplets(Circuit *circuit, grapheT *grph, int k_max);

Circuit *copier_circuit(Circuit *circuit);
int get_poids_triplet(grapheT *grph, int i, int j);

#endif