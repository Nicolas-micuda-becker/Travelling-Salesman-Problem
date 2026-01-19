#include "tsp.h"

void afficher_menu()
{
    printf("\n╔══════════════════════════════════════════════════════╗\n");
    printf("║      RÉSOLUTION DU PROBLÈME DU VOYAGEUR DE COMMERCE    ║\n");
    printf("╚══════════════════════════════════════════════════════╝\n");
    printf("\nOptions disponibles :\n");
    printf("  1. Résoudre un fichier TSP\n");
    printf("  2. Tester avec un graphe aléatoire\n");
    printf("  3. Créer un fichier TSP d'exemple\n");
    printf("  4. Quitter\n");
    printf("\nVotre choix : ");
}

void creer_fichier_exemple(const char *filename, int nb_villes)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL)
    {
        fprintf(stderr, "Erreur : impossible de créer le fichier %s\n", filename);
        return;
    }

    fprintf(file, "%d\n", nb_villes);

    srand(time(NULL));
    for (int i = 0; i < nb_villes; i++)
    {
        for (int j = 0; j < nb_villes; j++)
        {
            if (i == j)
            {
                fprintf(file, "0");
            }
            else
            {
                int distance = 10 + rand() % 91;
                fprintf(file, "%d", distance);
            }
            fprintf(file, j < nb_villes - 1 ? " " : "\n");
        }
    }

    fclose(file);
    printf("✓ Fichier '%s' créé avec %d villes\n", filename, nb_villes);
}

void resoudre_tsp_complet(const char *filename)
{
    printf("\n");
    printf("════════════════════════════════════════════════════════\n");
    printf("  RÉSOLUTION DU TSP : %s\n", filename);
    printf("════════════════════════════════════════════════════════\n\n");

    printf("▶ ÉTAPE 1 : Lecture du fichier TSP\n");
    printf("────────────────────────────────────────────────────────\n");
    grapheM *grph_mat = lire_fichier_tsp(filename);
    if (grph_mat == NULL)
    {
        fprintf(stderr, "Échec de la lecture du fichier\n");
        return;
    }
    afficher_grapheM(grph_mat);

    printf("\n▶ ÉTAPE 2 : Construction de la représentation triplets\n");
    printf("────────────────────────────────────────────────────────\n");
    grapheT *grph_tri = grapheM_vers_triplets(grph_mat);

    printf("\n▶ ÉTAPE 3 : Vérification de la connexité\n");
    printf("────────────────────────────────────────────────────────\n");
    printf("Vérification avec matrice d'adjacence :\n");
    int connexe_mat = est_connexe_mat(grph_mat);

    printf("\nVérification avec représentation triplets :\n");
    int connexe_tri = est_connexe_triplets(grph_tri);

    if (!connexe_mat || !connexe_tri)
    {
        printf("\nATTENTION : ATTENTION : Le graphe n'est pas connexe.\n");
        printf("   La résolution du TSP n'est pas possible.\n");
        free_grapheM(grph_mat);
        delete_grapheT(grph_tri);
        return;
    }

    printf("\n▶ ÉTAPE 4-5 : Génération d'un circuit hamiltonien initial\n");
    printf("────────────────────────────────────────────────────────\n");

    srand(time(NULL));
    Circuit *circuit = NULL;

    if (est_graphe_complet_mat(grph_mat))
    {
        printf("✓ Graphe complet détecté → circuit hamiltonien garanti\n");
        circuit = generer_circuit_aleatoire(grph_mat->vertices);

        if (circuit == NULL)
        {
            fprintf(stderr, "Échec de la génération du circuit\n");
            free_grapheM(grph_mat);
            delete_grapheT(grph_tri);
            return;
        }

        printf("✓ Circuit hamiltonien genere (permutation aleatoire)\n");
    }
    else
    {
        printf("ATTENTION : Graphe non complet détecté\n");
        circuit = generer_circuit_dfs(grph_mat);

        if (circuit == NULL)
        {
            printf("\nERREUR : ERREUR : Aucun circuit hamiltonien n'existe pour ce graphe\n");
            printf("   Le programme ne peut pas continuer.\n");
            free_grapheM(grph_mat);
            delete_grapheT(grph_tri);
            return;
        }
        printf("✓ Circuit hamiltonien genere (DFS)\n");
    }

    if (verifier_validite_circuit(circuit))
    {
        printf("✓ Circuit valide (toutes les arêtes existent)\n");
    }

    calculer_cout_circuit_mat(circuit, grph_mat);
    printf("Coût du circuit initial : %d\n", circuit->cout_total);
    afficher_circuit(circuit);

    int cout_initial = circuit->cout_total;

    Circuit *circuit_lk_mat = copier_circuit(circuit);

    printf("\n▶ ÉTAPE 6 : Application de l'heuristique 2-opt\n");
    printf("════════════════════════════════════════════════════════\n");

    printf("\nRésolution avec MATRICE D'ADJACENCE :\n");
    clock_t debut_2opt_mat = clock();
    heuristique_2opt_mat(circuit, grph_mat);
    clock_t fin_2opt_mat = clock();
    double temps_2opt_mat = (double)(fin_2opt_mat - debut_2opt_mat) / CLOCKS_PER_SEC * 1000;
    afficher_circuit(circuit);

    printf("\nRésolution avec TRIPLETS :\n");
    Circuit *circuit_tri = copier_circuit(circuit);
    clock_t debut_2opt_tri = clock();
    heuristique_2opt_triplets(circuit_tri, grph_tri);
    clock_t fin_2opt_tri = clock();
    double temps_2opt_tri = (double)(fin_2opt_tri - debut_2opt_tri) / CLOCKS_PER_SEC * 1000;
    afficher_circuit(circuit_tri);

    printf("\n▶ ÉTAPE 7 : Application de l'heuristique Lin-Kernighan\n");
    printf("════════════════════════════════════════════════════════\n");

    printf("\nRésolution avec MATRICE D'ADJACENCE :\n");
    int profondeur = 3;
    clock_t debut_lk_mat = clock();
    heuristique_lin_kernighan_mat(circuit_lk_mat, grph_mat, profondeur);
    clock_t fin_lk_mat = clock();
    double temps_lk_mat = (double)(fin_lk_mat - debut_lk_mat) / CLOCKS_PER_SEC * 1000;
    afficher_circuit(circuit_lk_mat);

    printf("\nRésolution avec TRIPLETS :\n");
    Circuit *circuit_lk_tri = copier_circuit(circuit);
    clock_t debut_lk_tri = clock();
    heuristique_lin_kernighan_triplets(circuit_lk_tri, grph_tri, profondeur);
    clock_t fin_lk_tri = clock();
    double temps_lk_tri = (double)(fin_lk_tri - debut_lk_tri) / CLOCKS_PER_SEC * 1000;
    afficher_circuit(circuit_lk_tri);

    printf("\n▶ RÉSUMÉ FINAL\n");
    printf("════════════════════════════════════════════════════════\n");
    printf("Fichier : %s\n", filename);
    printf("Nombre de villes : %d\n\n", grph_mat->vertices);

    double amelioration_2opt_mat = 100.0 * (cout_initial - circuit->cout_total) / cout_initial;
    double amelioration_2opt_tri = 100.0 * (cout_initial - circuit_tri->cout_total) / cout_initial;
    double amelioration_lk_mat = 100.0 * (cout_initial - circuit_lk_mat->cout_total) / cout_initial;
    double amelioration_lk_tri = 100.0 * (cout_initial - circuit_lk_tri->cout_total) / cout_initial;

    printf("┌─────────────────────────────────┬──────────┬──────────┐\n");
    printf("│ Méthode                         │ Matrice  │ Triplets │\n");
    printf("├─────────────────────────────────┼──────────┼──────────┤\n");
    printf("│ Circuit initial                 │ %8d │ %8d │\n", cout_initial, cout_initial);
    printf("│ Après 2-opt                     │ %8d │ %8d │\n", circuit->cout_total, circuit_tri->cout_total);
    printf("│   → Amélioration                │   %5.1f%% │   %5.1f%% │\n", amelioration_2opt_mat, amelioration_2opt_tri);
    printf("│ Après Lin-Kernighan             │ %8d │ %8d │\n", circuit_lk_mat->cout_total, circuit_lk_tri->cout_total);
    printf("│   → Amélioration                │   %5.1f%% │   %5.1f%% │\n", amelioration_lk_mat, amelioration_lk_tri);
    printf("└─────────────────────────────────┴──────────┴──────────┘\n");

    printf("\n ANALYSE DES PERFORMANCES :\n");
    printf("────────────────────────────────────────────────────────\n");

    printf("\n  TEMPS D'EXÉCUTION :\n");
    printf("  2-opt Matrice        : %.2f ms\n", temps_2opt_mat);
    printf("  2-opt Triplets       : %.2f ms (×%.1f)\n", temps_2opt_tri, temps_2opt_tri / temps_2opt_mat);
    printf("  Lin-Kernighan Matrice: %.2f ms\n", temps_lk_mat);
    printf("  Lin-Kernighan Triplets: %.2f ms (×%.1f)\n", temps_lk_tri, temps_lk_tri / temps_lk_mat);

    if (circuit->cout_total == circuit_tri->cout_total)
    {
        printf("\n• Matrice vs Triplets : Résultats identiques ✓\n");
        printf("  → Les deux représentations produisent la même solution\n");
        printf("  → Différence = performance d'exécution et mémoire\n");
    }

    if (circuit_lk_mat->cout_total < circuit->cout_total)
    {
        double gain_lk = 100.0 * (circuit->cout_total - circuit_lk_mat->cout_total) / circuit->cout_total;
        printf("\n• Lin-Kernighan surpasse 2-opt de %.1f%%\n", gain_lk);
    }
    else if (circuit_lk_mat->cout_total == circuit->cout_total)
    {
        printf("\n• 2-opt et Lin-Kernighan trouvent le même optimum local\n");
    }

    printf("\n✓ Résolution terminée avec succès !\n");
    printf("════════════════════════════════════════════════════════\n");

    free_circuit(circuit);
    free_circuit(circuit_tri);
    free_circuit(circuit_lk_mat);
    free_circuit(circuit_lk_tri);
    free_grapheM(grph_mat);
    delete_grapheT(grph_tri);
}

void test_graphe_aleatoire(int nb_villes)
{
    printf("\n");
    printf("════════════════════════════════════════════════════════\n");
    printf("  TEST AVEC GRAPHE ALÉATOIRE : %d villes\n", nb_villes);
    printf("════════════════════════════════════════════════════════\n\n");

    char filename[100];
    sprintf(filename, "tsp_temp_%d.txt", nb_villes);
    creer_fichier_exemple(filename, nb_villes);

    resoudre_tsp_complet(filename);
}

int main(int argc, char *argv[])
{
    printf("\n");
    printf("╔══════════════════════════════════════════════════════╗\n");
    printf("║                  PROJET FINAL                        ║\n");
    printf("║       PROBLÈME DU VOYAGEUR DE COMMERCE (TSP)         ║\n");
    printf("║                                                      ║\n");
    printf("║  Auteur : Nicolas MICUDA                             ║\n");
    printf("║  Date   : Janvier 2026                               ║\n");
    printf("╚══════════════════════════════════════════════════════╝\n");

    if (argc > 1)
    {
        printf("\nMode : Résolution directe du fichier %s\n", argv[1]);
        resoudre_tsp_complet(argv[1]);
        return 0;
    }

    int choix;
    int continuer = 1;

    while (continuer)
    {
        afficher_menu();

        if (scanf("%d", &choix) != 1)
        {
            while (getchar() != '\n')
                ;
            printf("Entrée invalide. Veuillez entrer un nombre.\n");
            continue;
        }

        switch (choix)
        {
        case 1:
        {
            printf("\nEntrez le nom du fichier TSP : ");
            char filename[256];
            scanf("%s", filename);
            resoudre_tsp_complet(filename);
            break;
        }

        case 2:
        {
            printf("\nEntrez le nombre de villes (recommandé : 5-20) : ");
            int nb_villes;
            if (scanf("%d", &nb_villes) != 1 || nb_villes < 3 || nb_villes > 100)
            {
                printf("Nombre invalide. Utilisation de 10 villes par défaut.\n");
                nb_villes = 10;
            }
            test_graphe_aleatoire(nb_villes);
            break;
        }

        case 3:
        {
            printf("\nEntrez le nombre de villes : ");
            int nb_villes;
            if (scanf("%d", &nb_villes) != 1 || nb_villes < 3 || nb_villes > 100)
            {
                printf("Nombre invalide. Utilisation de 10 villes par défaut.\n");
                nb_villes = 10;
            }
            printf("Entrez le nom du fichier (ex: mon_tsp.txt) : ");
            char filename[256];
            scanf("%s", filename);
            creer_fichier_exemple(filename, nb_villes);
            break;
        }
        case 4:
        {
            printf("\nMerci d'avoir utilisé ce programme. Au revoir !\n\n");
            continuer = 0;
            break;
        }

        default:
            printf("\nChoix invalide. Veuillez choisir entre 1 et 4.\n");
            break;
        }
    }

    return 0;
}
