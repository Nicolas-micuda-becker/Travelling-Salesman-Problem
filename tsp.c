#include "tsp.h"
#include <string.h>
#include <limits.h>

grapheM *lire_fichier_tsp(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier %s\n", filename);
        return NULL;
    }

    grapheM *grph = malloc(sizeof(grapheM));
    if (grph == NULL)
    {
        fprintf(stderr, "Erreur : allocation mémoire échouée\n");
        fclose(file);
        return NULL;
    }

    if (fscanf(file, "%d", &grph->vertices) != 1)
    {
        fprintf(stderr, "Erreur : format de fichier invalide (nombre de villes)\n");
        free(grph);
        fclose(file);
        return NULL;
    }

    if (grph->vertices <= 0 || grph->vertices > 10000)
    {
        fprintf(stderr, "Erreur : nombre de villes invalide (%d)\n", grph->vertices);
        free(grph);
        fclose(file);
        return NULL;
    }

    grph->adj = malloc(grph->vertices * sizeof(int *));
    if (grph->adj == NULL)
    {
        fprintf(stderr, "Erreur : allocation mémoire échouée pour la matrice\n");
        free(grph);
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < grph->vertices; i++)
    {
        grph->adj[i] = malloc(grph->vertices * sizeof(int));
        if (grph->adj[i] == NULL)
        {
            fprintf(stderr, "Erreur : allocation mémoire échouée\n");
            for (int j = 0; j < i; j++)
            {
                free(grph->adj[j]);
            }
            free(grph->adj);
            free(grph);
            fclose(file);
            return NULL;
        }
    }

    for (int i = 0; i < grph->vertices; i++)
    {
        for (int j = 0; j < grph->vertices; j++)
        {
            if (fscanf(file, "%d", &grph->adj[i][j]) != 1)
            {
                fprintf(stderr, "Erreur : format de fichier invalide à la position [%d][%d]\n", i, j);
                free_grapheM(grph);
                fclose(file);
                return NULL;
            }

            if (i == j && grph->adj[i][j] != 0)
            {
                fprintf(stderr, "Avertissement : distance[%d][%d] devrait être 0\n", i, j);
            }

            if (grph->adj[i][j] < 0)
            {
                fprintf(stderr, "Erreur : distance négative détectée [%d][%d] = %d\n",
                        i, j, grph->adj[i][j]);
                free_grapheM(grph);
                fclose(file);
                return NULL;
            }
        }
    }

    fclose(file);
    printf("✓ Fichier TSP lu avec succes : %d villes\n", grph->vertices);
    return grph;
}

void free_grapheM(grapheM *grph)
{
    if (grph == NULL)
        return;

    if (grph->adj != NULL)
    {
        for (int i = 0; i < grph->vertices; i++)
        {
            if (grph->adj[i] != NULL)
            {
                free(grph->adj[i]);
            }
        }
        free(grph->adj);
    }
    free(grph);
}

void afficher_grapheM(grapheM *grph)
{
    if (grph == NULL)
    {
        printf("Graphe : NULL\n");
        return;
    }

    printf("\n=== Donnees TSP ===\n");
    printf("Nombre de villes : %d\n", grph->vertices);
    printf("Matrice des distances :\n");

    int max_affichage = (grph->vertices > 10) ? 10 : grph->vertices;

    for (int i = 0; i < max_affichage; i++)
    {
        for (int j = 0; j < max_affichage; j++)
        {
            printf("%4d ", grph->adj[i][j]);
        }
        if (grph->vertices > 10)
            printf("...");
        printf("\n");
    }

    if (grph->vertices > 10)
    {
        printf("... (affichage tronque a 10x10)\n");
    }
    printf("===================\n\n");
}

grapheT *grapheM_vers_triplets(grapheM *grph)
{
    if (grph == NULL)
        return NULL;

    grapheT *grph_t = new_grapheT(grph->vertices);

    for (int i = 0; i < grph->vertices; i++)
    {
        for (int j = 0; j < grph->vertices; j++)
        {
            if (i != j && grph->adj[i][j] > 0)
            {
                add_edge_weightT(grph_t, i, j, grph->adj[i][j]);
            }
        }
    }

    printf("Graphe en triplets cree (%d aretes)\n", grph_t->nba);
    return grph_t;
}

int est_connexe_mat(grapheM *grph)
{
    if (grph == NULL || grph->vertices == 0)
        return 0;

    int n = grph->vertices;
    int *visite = calloc(n, sizeof(int));
    int *file = malloc(n * sizeof(int));
    int debut = 0, fin = 0;

    file[fin++] = 0;
    visite[0] = 1;
    int nb_visites = 1;

    while (debut < fin)
    {
        int u = file[debut++];

        for (int v = 0; v < n; v++)
        {
            if (grph->adj[u][v] > 0 && !visite[v])
            {
                visite[v] = 1;
                file[fin++] = v;
                nb_visites++;
            }
        }
    }

    free(visite);
    free(file);

    int connexe = (nb_visites == n);
    if (connexe)
    {
        printf("✓ Le graphe est connexe\n");
    }
    else
    {
        printf("✗ Le graphe n'est PAS connexe (%d/%d sommets accessibles)\n", nb_visites, n);
    }

    return connexe;
}

int est_connexe_triplets(grapheT *grph)
{
    if (grph == NULL || grph->nbs == 0)
        return 0;

    int n = grph->nbs;
    int *visite = calloc(n, sizeof(int));
    int *file = malloc(n * sizeof(int));
    int debut = 0, fin = 0;

    file[fin++] = 0;
    visite[0] = 1;
    int nb_visites = 1;

    while (debut < fin)
    {
        int u = file[debut++];

        for (int k = 0; k < grph->nba; k++)
        {
            if (grph->aretes[k].i == u)
            {
                int v = grph->aretes[k].j;
                if (!visite[v])
                {
                    visite[v] = 1;
                    file[fin++] = v;
                    nb_visites++;
                }
            }
        }
    }

    free(visite);
    free(file);

    int connexe = (nb_visites == n);
    if (connexe)
    {
        printf("✓ Le graphe est connexe\n");
    }
    else
    {
        printf("✗ Le graphe n'est PAS connexe (%d/%d sommets accessibles)\n", nb_visites, n);
    }

    return connexe;
}

int est_graphe_complet_mat(grapheM *grph)
{
    if (grph == NULL)
        return 0;

    int n = grph->vertices;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i != j && grph->adj[i][j] == 0)
            {
                return 0;
            }
        }
    }

    return 1;
}

Circuit *new_circuit(int taille)
{
    Circuit *circuit = malloc(sizeof(Circuit));
    if (circuit == NULL)
        return NULL;

    circuit->sommets = malloc(taille * sizeof(int));
    if (circuit->sommets == NULL)
    {
        free(circuit);
        return NULL;
    }

    circuit->taille = taille;
    circuit->cout_total = 0;

    return circuit;
}

void free_circuit(Circuit *circuit)
{
    if (circuit == NULL)
        return;

    if (circuit->sommets != NULL)
    {
        free(circuit->sommets);
    }
    free(circuit);
}

void afficher_circuit(Circuit *circuit)
{
    if (circuit == NULL)
    {
        printf("Circuit : NULL\n");
        return;
    }

    printf("\n=== Circuit ===\n");
    printf("Taille : %d villes\n", circuit->taille);
    printf("Cout total : %d\n", circuit->cout_total);
    printf("Parcours : ");

    int max_affichage = (circuit->taille > 20) ? 20 : circuit->taille;
    for (int i = 0; i < max_affichage; i++)
    {
        printf("%d", circuit->sommets[i]);
        if (i < circuit->taille - 1)
            printf(" -> ");
    }
    if (circuit->taille > 20)
        printf(" ... ");
    printf(" -> %d (retour)\n", circuit->sommets[0]);
    printf("===============\n\n");
}

Circuit *generer_circuit_aleatoire(int n)
{
    if (n <= 0)
        return NULL;

    Circuit *circuit = new_circuit(n);
    if (circuit == NULL)
        return NULL;

    for (int i = 0; i < n; i++)
    {
        circuit->sommets[i] = i;
    }

    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);

        int temp = circuit->sommets[i];
        circuit->sommets[i] = circuit->sommets[j];
        circuit->sommets[j] = temp;
    }

    printf("✓ Circuit hamiltonien genere (permutation aleatoire)\n");
    return circuit;
}

int dfs_hamiltonien(grapheM *grph, int *chemin, int *visite, int pos, int n)
{

    if (pos == n)
    {

        int dernier = chemin[pos - 1];
        int premier = chemin[0];
        return (grph->adj[dernier][premier] != 0);
    }

    for (int v = 0; v < n; v++)
    {
        if (!visite[v])
        {

            if (pos == 0 || grph->adj[chemin[pos - 1]][v] != 0)
            {

                chemin[pos] = v;
                visite[v] = 1;

                if (dfs_hamiltonien(grph, chemin, visite, pos + 1, n))
                {
                    return 1;
                }

                visite[v] = 0;
            }
        }
    }

    return 0;
}

Circuit *generer_circuit_dfs(grapheM *grph)
{
    if (grph == NULL)
        return NULL;

    int n = grph->vertices;
    Circuit *circuit = new_circuit(n);
    if (circuit == NULL)
        return NULL;

    int *visite = calloc(n, sizeof(int));
    if (visite == NULL)
    {
        free_circuit(circuit);
        return NULL;
    }

    printf("Recherche par backtracking (DFS)...\n");

    if (dfs_hamiltonien(grph, circuit->sommets, visite, 0, n))
    {
        printf("✓ Circuit hamiltonien trouve par DFS\n");
        free(visite);
        return circuit;
    }

    printf("✗ Aucun circuit hamiltonien trouve (DFS)\n");
    free(visite);
    free_circuit(circuit);
    return NULL;
}

int verifier_validite_circuit(Circuit *circuit)
{
    if (circuit == NULL || circuit->sommets == NULL)
    {
        printf("✗ Circuit invalide : pointeur NULL\n");
        return 0;
    }

    int n = circuit->taille;
    int *present = calloc(n, sizeof(int));

    for (int i = 0; i < n; i++)
    {
        int sommet = circuit->sommets[i];

        if (sommet < 0 || sommet >= n)
        {
            printf("✗ Circuit invalide : sommet %d hors limites\n", sommet);
            free(present);
            return 0;
        }

        if (present[sommet])
        {
            printf("✗ Circuit invalide : sommet %d apparait plusieurs fois\n", sommet);
            free(present);
            return 0;
        }

        present[sommet] = 1;
    }

    free(present);

    return 1;
}

int calculer_cout_circuit_mat(Circuit *circuit, grapheM *grph)
{
    if (circuit == NULL || grph == NULL)
        return -1;
    if (!verifier_validite_circuit(circuit))
        return -1;

    int cout = 0;
    int n = circuit->taille;

    for (int i = 0; i < n; i++)
    {
        int depart = circuit->sommets[i];
        int arrivee = circuit->sommets[(i + 1) % n];

        int distance = grph->adj[depart][arrivee];
        if (distance == 0 && depart != arrivee)
        {
            printf("✗ Circuit invalide : pas d'arête entre %d et %d\n", depart, arrivee);
            return -1;
        }

        cout += distance;
    }

    printf("✓ Circuit valide (toutes les arêtes existent)\n");
    circuit->cout_total = cout;
    return cout;
}

int get_poids_triplet(grapheT *grph, int i, int j)
{
    for (int k = 0; k < grph->nba; k++)
    {
        if (grph->aretes[k].i == i && grph->aretes[k].j == j)
        {
            return grph->aretes[k].poids;
        }
    }
    return INF;
}

int calculer_cout_circuit_triplets(Circuit *circuit, grapheT *grph)
{
    if (circuit == NULL || grph == NULL)
        return -1;
    if (!verifier_validite_circuit(circuit))
        return -1;

    int cout = 0;
    int n = circuit->taille;

    for (int i = 0; i < n; i++)
    {
        int depart = circuit->sommets[i];
        int arrivee = circuit->sommets[(i + 1) % n];

        int distance = get_poids_triplet(grph, depart, arrivee);
        if (distance == INF)
        {
            printf("✗ Circuit invalide : pas d'arete entre %d et %d\n", depart, arrivee);
            return -1;
        }

        cout += distance;
    }

    printf("✓ Circuit valide (toutes les aretes existent)\n");
    circuit->cout_total = cout;
    return cout;
}

void inverser_segment(Circuit *circuit, int i, int j)
{
    if (circuit == NULL || i < 0 || j >= circuit->taille || i >= j)
        return;

    while (i < j)
    {
        int temp = circuit->sommets[i];
        circuit->sommets[i] = circuit->sommets[j];
        circuit->sommets[j] = temp;
        i++;
        j--;
    }
}

int heuristique_2opt_mat(Circuit *circuit, grapheM *grph)
{
    if (circuit == NULL || grph == NULL)
        return 0;

    int n = circuit->taille;
    int ameliorations = 0;
    int amelioration_trouvee = 1;

    printf("\n--- Demarrage de l'heuristique 2-opt (matrice) ---\n");
    int cout_initial = calculer_cout_circuit_mat(circuit, grph);

    while (amelioration_trouvee)
    {
        amelioration_trouvee = 0;

        for (int i = 0; i < n - 1; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                int a = circuit->sommets[i];
                int b = circuit->sommets[(i + 1) % n];
                int c = circuit->sommets[j];
                int d = circuit->sommets[(j + 1) % n];

                int cout_avant = grph->adj[a][b] + grph->adj[c][d];
                int cout_apres = grph->adj[a][c] + grph->adj[b][d];

                if (cout_apres < cout_avant)
                {
                    inverser_segment(circuit, i + 1, j);
                    ameliorations++;
                    amelioration_trouvee = 1;
                }
            }
        }
    }

    int cout_final = calculer_cout_circuit_mat(circuit, grph);
    printf("Cout initial : %d → Cout final : %d (%.1f%%)\n",
           cout_initial, cout_final,
           100.0 * (cout_initial - cout_final) / cout_initial);
    printf("--- Fin de l'heuristique 2-opt ---\n\n");

    return ameliorations;
}

int heuristique_2opt_triplets(Circuit *circuit, grapheT *grph)
{
    if (circuit == NULL || grph == NULL)
        return 0;

    int n = circuit->taille;
    int ameliorations = 0;
    int amelioration_trouvee = 1;

    printf("\n--- Demarrage de l'heuristique 2-opt (triplets) ---\n");
    int cout_initial = calculer_cout_circuit_triplets(circuit, grph);

    while (amelioration_trouvee)
    {
        amelioration_trouvee = 0;

        for (int i = 0; i < n - 1; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                int a = circuit->sommets[i];
                int b = circuit->sommets[(i + 1) % n];
                int c = circuit->sommets[j];
                int d = circuit->sommets[(j + 1) % n];

                int cout_avant = get_poids_triplet(grph, a, b) + get_poids_triplet(grph, c, d);
                int cout_apres = get_poids_triplet(grph, a, c) + get_poids_triplet(grph, b, d);

                if (cout_apres < cout_avant)
                {
                    inverser_segment(circuit, i + 1, j);
                    ameliorations++;
                    amelioration_trouvee = 1;
                }
            }
        }
    }

    int cout_final = calculer_cout_circuit_triplets(circuit, grph);
    printf("Cout initial : %d → Cout final : %d (%.1f%%)\n",
           cout_initial, cout_final,
           100.0 * (cout_initial - cout_final) / cout_initial);
    printf("--- Fin de l'heuristique 2-opt ---\n\n");

    return ameliorations;
}

Circuit *copier_circuit(Circuit *circuit)
{
    if (circuit == NULL)
        return NULL;

    Circuit *copie = new_circuit(circuit->taille);
    if (copie == NULL)
        return NULL;

    for (int i = 0; i < circuit->taille; i++)
    {
        copie->sommets[i] = circuit->sommets[i];
    }
    copie->cout_total = circuit->cout_total;

    return copie;
}

int comparer_voisins(const void *a, const void *b)
{
    Voisin *v1 = (Voisin *)a;
    Voisin *v2 = (Voisin *)b;
    return v1->distance - v2->distance;
}

Voisin **construire_listes_voisins(grapheM *grph)
{
    int n = grph->vertices;
    Voisin **listes = malloc(n * sizeof(Voisin *));

    for (int i = 0; i < n; i++)
    {
        listes[i] = malloc(n * sizeof(Voisin));

        for (int j = 0; j < n; j++)
        {
            listes[i][j].sommet = j;
            listes[i][j].distance = (i == j) ? INF : grph->adj[i][j];
        }

        qsort(listes[i], n, sizeof(Voisin), comparer_voisins);
    }

    return listes;
}

void free_listes_voisins(Voisin **listes, int n)
{
    if (listes == NULL)
        return;
    for (int i = 0; i < n; i++)
    {
        free(listes[i]);
    }
    free(listes);
}

int calculer_gain_2opt(grapheM *grph, Circuit *circuit, int i, int j)
{
    int n = circuit->taille;
    int a = circuit->sommets[i];
    int b = circuit->sommets[(i + 1) % n];
    int c = circuit->sommets[j];
    int d = circuit->sommets[(j + 1) % n];

    int cout_avant = grph->adj[a][b] + grph->adj[c][d];
    int cout_apres = grph->adj[a][c] + grph->adj[b][d];

    return cout_avant - cout_apres;
}

int calculer_gain_3opt_config1(grapheM *grph, Circuit *circuit, int i, int j, int k)
{
    int n = circuit->taille;
    int a1 = circuit->sommets[i];
    int a2 = circuit->sommets[(i + 1) % n];
    int b1 = circuit->sommets[j];
    int b2 = circuit->sommets[(j + 1) % n];
    int c1 = circuit->sommets[k];
    int c2 = circuit->sommets[(k + 1) % n];

    int cout_avant = grph->adj[a1][a2] + grph->adj[b1][b2] + grph->adj[c1][c2];
    int cout_apres = grph->adj[a1][b1] + grph->adj[a2][c1] + grph->adj[b2][c2];

    return cout_avant - cout_apres;
}

int calculer_gain_3opt_config2(grapheM *grph, Circuit *circuit, int i, int j, int k)
{
    int n = circuit->taille;
    int a1 = circuit->sommets[i];
    int a2 = circuit->sommets[(i + 1) % n];
    int c1 = circuit->sommets[k];
    int c2 = circuit->sommets[(k + 1) % n];

    (void)j;

    int cout_avant = grph->adj[a1][a2] + grph->adj[c1][c2];
    int cout_apres = grph->adj[a1][c1] + grph->adj[a2][c2];

    return cout_avant - cout_apres;
}

void appliquer_3opt(Circuit *circuit, int i, int j, int k, int config)
{
    int n = circuit->taille;

    int *temp = malloc(n * sizeof(int));
    for (int idx = 0; idx < n; idx++)
    {
        temp[idx] = circuit->sommets[idx];
    }

    if (config == 1)
    {

        int pos = i + 1;

        for (int idx = j; idx > i; idx--)
        {
            circuit->sommets[pos++] = temp[idx];
        }

        for (int idx = k; idx > j; idx--)
        {
            circuit->sommets[pos++] = temp[idx];
        }

        for (int idx = k + 1; idx < n; idx++)
        {
            circuit->sommets[idx] = temp[idx];
        }
    }
    else
    {
        inverser_segment(circuit, i + 1, k);
    }

    free(temp);
}

Mouvement chercher_meilleur_2opt(grapheM *grph, Circuit *circuit, Voisin **listes,
                                 int *dont_look, int k_voisins)
{
    int n = circuit->taille;
    Mouvement meilleur = {0, 0, 0, 0, 0};

    for (int i = 0; i < n; i++)
    {
        if (dont_look[i])
            continue;

        int sommet_i = circuit->sommets[i];

        for (int v = 0; v < k_voisins && v < n; v++)
        {
            int sommet_proche = listes[sommet_i][v].sommet;

            int j = -1;
            for (int pos = 0; pos < n; pos++)
            {
                if (circuit->sommets[pos] == sommet_proche)
                {
                    j = pos;
                    break;
                }
            }

            if (j != -1 && j > i + 1)
            {
                int gain = calculer_gain_2opt(grph, circuit, i, j);
                if (gain > meilleur.gain)
                {
                    meilleur.i = i;
                    meilleur.j = j;
                    meilleur.gain = gain;
                    meilleur.type = 2;
                }
            }
        }
    }

    return meilleur;
}

Mouvement chercher_meilleur_3opt(grapheM *grph, Circuit *circuit, int *dont_look)
{
    int n = circuit->taille;
    Mouvement meilleur = {0, 0, 0, 0, 0};

    for (int i = 0; i < n - 2; i++)
    {
        if (dont_look[circuit->sommets[i]])
            continue;

        for (int j = i + 1; j < n - 1; j++)
        {
            for (int k = j + 1; k < n; k++)
            {

                int gain1 = calculer_gain_3opt_config1(grph, circuit, i, j, k);
                if (gain1 > meilleur.gain)
                {
                    meilleur.i = i;
                    meilleur.j = j;
                    meilleur.gain = gain1;
                    meilleur.type = 3;
                    meilleur.config = 1;
                }

                int gain2 = calculer_gain_3opt_config2(grph, circuit, i, j, k);
                if (gain2 > meilleur.gain)
                {
                    meilleur.i = i;
                    meilleur.j = j;
                    meilleur.gain = gain2;
                    meilleur.type = 3;
                    meilleur.config = 2;
                }
            }
        }
    }

    return meilleur;
}

int heuristique_lin_kernighan_mat(Circuit *circuit, grapheM *grph, int k_max)
{
    if (circuit == NULL || grph == NULL)
        return 0;

    int n = circuit->taille;
    int ameliorations_totales = 0;

    int k_voisins = (n < 20) ? n : 20;

    printf("\n╔════════════════════════════════════════════════════════╗\n");
    printf("║   HEURISTIQUE LIN-KERNIGHAN                            ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n\n");

    int cout_initial = calculer_cout_circuit_mat(circuit, grph);

    Voisin **listes = construire_listes_voisins(grph);

    int *dont_look = calloc(n, sizeof(int));

    int iteration = 0;
    int amelioration_trouvee = 1;

    while (amelioration_trouvee)
    {
        amelioration_trouvee = 0;
        iteration++;

        Mouvement meilleur_2opt = chercher_meilleur_2opt(grph, circuit, listes,
                                                         dont_look, k_voisins);

        Mouvement meilleur_3opt = {0, 0, 0, 0, 0};
        if (k_max >= 3)
        {
            meilleur_3opt = chercher_meilleur_3opt(grph, circuit, dont_look);
        }

        Mouvement meilleur;
        if (meilleur_2opt.gain >= meilleur_3opt.gain)
        {
            meilleur = meilleur_2opt;
        }
        else
        {
            meilleur = meilleur_3opt;
        }

        if (meilleur.gain > 0)
        {
            if (meilleur.type == 2)
            {
                inverser_segment(circuit, meilleur.i + 1, meilleur.j);
            }
            else if (meilleur.type == 3)
            {
                appliquer_3opt(circuit, meilleur.i, meilleur.j,
                               meilleur.j + 1, meilleur.config);
            }

            ameliorations_totales++;
            amelioration_trouvee = 1;

            if (meilleur.type == 2)
            {
                dont_look[circuit->sommets[meilleur.i]] = 0;
                dont_look[circuit->sommets[meilleur.j]] = 0;
            }
            else if (meilleur.type == 3)
            {
                dont_look[circuit->sommets[meilleur.i]] = 0;
                dont_look[circuit->sommets[meilleur.j]] = 0;
                dont_look[circuit->sommets[meilleur.j + 1]] = 0;
            }
        }
        else
        {
            for (int i = 0; i < n; i++)
            {
                dont_look[circuit->sommets[i]] = 1;
            }
        }

        if (iteration >= 1000)
        {
            printf("\nATTENTION : Limite d'itérations atteinte (1000)\n");
            break;
        }
    }

    int cout_final = calculer_cout_circuit_mat(circuit, grph);
    int amelioration = cout_initial - cout_final;

    printf("Coût initial : %d → Coût final : %d (amélioration : %.1f%%)\n",
           cout_initial, cout_final, 100.0 * amelioration / cout_initial);

    free_listes_voisins(listes, n);
    free(dont_look);

    return ameliorations_totales;
}

int comparer_voisins_t(const void *a, const void *b)
{
    VoisinT *v1 = (VoisinT *)a;
    VoisinT *v2 = (VoisinT *)b;
    return v1->distance - v2->distance;
}

VoisinT **construire_listes_voisins_triplets(grapheT *grph)
{
    int n = grph->nbs;
    VoisinT **listes = malloc(n * sizeof(VoisinT *));

    for (int i = 0; i < n; i++)
    {
        listes[i] = malloc(n * sizeof(VoisinT));

        for (int j = 0; j < n; j++)
        {
            listes[i][j].sommet = j;
            listes[i][j].distance = (i == j) ? INF : get_poids_triplet(grph, i, j);
        }

        qsort(listes[i], n, sizeof(VoisinT), comparer_voisins_t);
    }

    return listes;
}

void free_listes_voisins_triplets(VoisinT **listes, int n)
{
    if (listes == NULL)
        return;
    for (int i = 0; i < n; i++)
    {
        free(listes[i]);
    }
    free(listes);
}

int calculer_gain_2opt_triplets(grapheT *grph, Circuit *circuit, int i, int j)
{
    int n = circuit->taille;
    int a = circuit->sommets[i];
    int b = circuit->sommets[(i + 1) % n];
    int c = circuit->sommets[j];
    int d = circuit->sommets[(j + 1) % n];

    int cout_avant = get_poids_triplet(grph, a, b) + get_poids_triplet(grph, c, d);
    int cout_apres = get_poids_triplet(grph, a, c) + get_poids_triplet(grph, b, d);

    if (cout_avant == INF || cout_apres == INF)
        return -1;

    return cout_avant - cout_apres;
}

Mouvement chercher_meilleur_2opt_triplets(grapheT *grph, Circuit *circuit, VoisinT **listes,
                                          int *dont_look, int k_voisins)
{
    int n = circuit->taille;
    Mouvement meilleur = {0, 0, 0, 0, 0};

    for (int i = 0; i < n; i++)
    {
        if (dont_look[i])
            continue;

        int sommet_i = circuit->sommets[i];

        for (int v = 0; v < k_voisins && v < n; v++)
        {
            int sommet_proche = listes[sommet_i][v].sommet;

            int j = -1;
            for (int pos = 0; pos < n; pos++)
            {
                if (circuit->sommets[pos] == sommet_proche)
                {
                    j = pos;
                    break;
                }
            }

            if (j != -1 && j > i + 1)
            {
                int gain = calculer_gain_2opt_triplets(grph, circuit, i, j);
                if (gain > meilleur.gain)
                {
                    meilleur.i = i;
                    meilleur.j = j;
                    meilleur.gain = gain;
                    meilleur.type = 2;
                }
            }
        }
    }

    return meilleur;
}

int heuristique_lin_kernighan_triplets(Circuit *circuit, grapheT *grph, int k_max)
{
    if (circuit == NULL || grph == NULL)
        return 0;

    (void)k_max;

    int n = circuit->taille;
    int ameliorations_totales = 0;

    int k_voisins = (n < 20) ? n : 20;

    printf("\n╔════════════════════════════════════════════════════════╗\n");
    printf("║   HEURISTIQUE LIN-KERNIGHAN (TRIPLETS)                ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n\n");

    int cout_initial = calculer_cout_circuit_triplets(circuit, grph);

    VoisinT **listes = construire_listes_voisins_triplets(grph);

    int *dont_look = calloc(n, sizeof(int));

    int iteration = 0;
    int amelioration_trouvee = 1;

    while (amelioration_trouvee)
    {
        amelioration_trouvee = 0;
        iteration++;

        Mouvement meilleur = chercher_meilleur_2opt_triplets(grph, circuit, listes,
                                                             dont_look, k_voisins);

        if (meilleur.gain > 0)
        {
            inverser_segment(circuit, meilleur.i + 1, meilleur.j);
            ameliorations_totales++;
            amelioration_trouvee = 1;

            dont_look[circuit->sommets[meilleur.i]] = 0;
            dont_look[circuit->sommets[meilleur.j]] = 0;
        }
        else
        {
            for (int i = 0; i < n; i++)
            {
                dont_look[circuit->sommets[i]] = 1;
            }
        }

        if (iteration >= 1000)
        {
            printf("\nATTENTION : Limite d'itérations atteinte (1000)\n");
            break;
        }
    }

    int cout_final = calculer_cout_circuit_triplets(circuit, grph);
    int amelioration = cout_initial - cout_final;

    printf("Coût initial : %d → Coût final : %d (amélioration : %.1f%%)\n",
           cout_initial, cout_final, 100.0 * amelioration / cout_initial);

    free_listes_voisins_triplets(listes, n);
    free(dont_look);

    return ameliorations_totales;
}
