CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99
LDFLAGS = -lm
SOURCES = main.c triplets.c tsp.c
OBJECTS = $(SOURCES:.c=.o)
EXECUTABLE = tsp_solver
GREEN = \033[0;32m
YELLOW = \033[1;33m
RED = \033[0;31m
NC = \033[0m 
all: $(EXECUTABLE)
	@echo "$(GREEN)✓ Compilation terminée avec succès !$(NC)"
	@echo "$(YELLOW)Pour exécuter : ./$(EXECUTABLE)$(NC)"
$(EXECUTABLE): $(OBJECTS)
	@echo "$(YELLOW)Liaison de l'exécutable...$(NC)"
	$(CC) $(OBJECTS) -o $(EXECUTABLE) $(LDFLAGS)
%.o: %.c
	@echo "$(YELLOW)Compilation de $<...$(NC)"
	$(CC) $(CFLAGS) -c $< -o $@
main.o: main.c tsp.h triplets.h
triplets.o: triplets.c triplets.h
tsp.o: tsp.c tsp.h triplets.h
test: $(EXECUTABLE)
	@echo "$(YELLOW)Test avec le fichier test_20_villes_complet.txt...$(NC)"
	@./$(EXECUTABLE) ./tests/test_20_villes_complet.txt
run: $(EXECUTABLE)
	@echo "$(GREEN)Lancement du programme...$(NC)"
	@./$(EXECUTABLE)
clean:
	@echo "$(RED)Nettoyage des fichiers objets...$(NC)"
	rm -f $(OBJECTS)
	@echo "$(GREEN)✓ Nettoyage terminé$(NC)"
fclean: clean
	@echo "$(RED)Suppression de l'exécutable...$(NC)"
	rm -f $(EXECUTABLE)
	@echo "$(GREEN)✓ Nettoyage complet terminé$(NC)"
clean-temp:
	@echo "$(RED)Suppression des fichiers TSP temporaires...$(NC)"
	rm -f tsp_temp_*.txt
	@echo "$(GREEN)✓ Fichiers temporaires supprimés$(NC)"
re: fclean all
help:
	@echo "$(GREEN)═══════════════════════════════════════════════════════$(NC)"
	@echo "$(YELLOW)  Makefile - Projet TSP (Voyageur de Commerce)$(NC)"
	@echo "$(GREEN)═══════════════════════════════════════════════════════$(NC)"
	@echo ""
	@echo "Commandes disponibles :"
	@echo "  $(YELLOW)make$(NC)            - Compile le projet"
	@echo "  $(YELLOW)make run$(NC)        - Compile et exécute le programme (mode interactif)"
	@echo "  $(YELLOW)make test$(NC)       - Compile et lance un test automatique"
	@echo "  $(YELLOW)make clean$(NC)      - Supprime les fichiers objets (.o)"
	@echo "  $(YELLOW)make fclean$(NC)     - Supprime les fichiers objets et l'exécutable"
	@echo "  $(YELLOW)make clean-temp$(NC) - Supprime les fichiers TSP temporaires"
	@echo "  $(YELLOW)make re$(NC)         - Recompile complètement le projet"
	@echo "  $(YELLOW)make help$(NC)       - Affiche cette aide"
	@echo ""
	@echo "Exemples d'utilisation :"
	@echo "  $(GREEN)./$(EXECUTABLE)$(NC)                    - Mode interactif"
	@echo "  $(GREEN)./$(EXECUTABLE) mon_fichier.txt$(NC)   - Résout un fichier TSP spécifique"
	@echo ""
.PHONY: all clean fclean re test run help clean-temp
