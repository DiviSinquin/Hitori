#include "grid.h"
#include "hitori.h"

// fonction qui alloue la mémoire d'une grille
void grid_allocate(grid_t *g, int size) {
  g->size = size; // dereference of g to get the size of the grid
  g->grid = (cell_t **)malloc(
      size * sizeof(cell_t *)); // dereference of g to get the array of pointers
  if (g->grid == NULL) {
    free(g->grid);
    fprintf(stderr, "memory not allocated \n");
    exit(EXIT_FAILURE);
  }
  for (int i = 0; i < size; i++) {
    g->grid[i] = (cell_t *)malloc(size * sizeof(cell_t));
    if ((g->grid[i]) == NULL) {
      for (int j = 0; j < i; j++) {
        free(g->grid[j]);
      }
      free(g->grid);
      fprintf(stderr, "memory not allocated \n");
      exit(EXIT_FAILURE);
    }
    for (int k = 0; k < size; k++) {
      (g->grid[i][k]).color = GREY;
    }
  }
}

// fonction qui déalloue la mémoire d'une grille allouée par grid_allocate
void grid_free(const grid_t *g) {
  int size = g->size;
  for (int i = 0; i < size; i++) {
    free(g->grid[i]);
  }
  free(g->grid);
}

// fonction qui affiche une grille dans un fichier, avec les informations
// de consistence et de validité
void grid_print(const grid_t *g, FILE *fd) {
  int size = g->size;
  if (g->grid == NULL) {
    return;
  }
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if ((g->grid[i][j]).color == GREY) {
        fprintf(fd, "\e[48;5;246m %c \e[0m", (g->grid[i][j]).ch);
      } else if ((g->grid[i][j]).color == WHITE) {
        fprintf(fd, "\e[48;5;231m %c \e[0m", (g->grid[i][j]).ch);
      } else if ((g->grid[i][j]).color == BLACK) {
        fprintf(fd, "\e[48;5;232m %c \e[0m", (g->grid[i][j]).ch);
      }
    }
    fprintf(fd, "\033[0m\n");
  }
  fprintf(fd, "Input grid is consistent: \t%d/1\n", is_consistent(g));
  fprintf(fd, "Input grid is valid: \t\t%d/1\n", is_valid(g));
}

// fonction qui colorie une cellule en noire , blanc ou gris
void set_color(int i, int j, grid_t *g, color_t c) {
  int size = g->size;
  if (g == NULL) {
    errx(EXIT_FAILURE, "the grid input is null");
  } else if (i > size || j > size || i < 0 || j < 0) {
    errx(EXIT_FAILURE, "index out of bounds");
  } else if (c != GREY && c != BLACK && c != WHITE) {
    errx(EXIT_FAILURE, "invalid color");
  }
  (g->grid[i][j]).color = c;
}

// fonction qui permet de récuperer la couleur d'une cellule
char get_color(int i, int j, const grid_t *g) {
  int size = g->size;
  if (g == NULL) {
    errx(EXIT_FAILURE, "the grid input is null");
  } else if (i > size || j > size || i < 0 || j < 0) {
    errx(EXIT_FAILURE, "index out of bounds");
  }

  color_t c;
  c = (g->grid[i][j]).color;
  return c;
}

// fonction qui permet d'affecter une valeur à une cellule
void set_value(int i, int j, grid_t *g, char c) {
  int size = g->size;
  if (g == NULL) {
    errx(EXIT_FAILURE, "the grid input is null");
  } else if (i > size || j > size) {
    errx(EXIT_FAILURE, "index out of bounds");
  }
  (g->grid[i][j]).ch = c;
}

// fonction qui permet de récuperer la valeur d'une cellule
char get_value(int i, int j, const grid_t *g) {
  int size = g->size;
  if (g == NULL) {
    errx(EXIT_FAILURE, "the grid input is null");
  } else if (i > size || j > size || i < 0 || j < 0) {
    errx(EXIT_FAILURE, "index out of bounds");
  }
  char c;
  c = (g->grid[i][j]).ch;
  return c;
}

// fonction qui assure la première consistence de la grille : deux cellules
//  de même valeur présentent sur la même ligne/colonne ne peuvent être
// toutes les deux blanches
static bool is_consistent_a(const grid_t *g) {
  int size = g->size;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if ((g->grid[i][j]).color == WHITE) {
        char c = get_value(i, j, g);
        for (int k = j + 1; k < size; k++) {
          if ((g->grid[i][k]).color == WHITE && get_value(i, k, g) == c)
            return (false);
        }

      } else if ((g->grid[j][i]).color == WHITE) {
        char d = get_value(j, i, g);
        for (int l = j + 1; l < size; l++) {
          if ((g->grid[l][i]).color == WHITE && get_value(l, i, g) == d) {
            return (false);
          }
        }
      }
    }
  }
  return (true);
}

// fonction qui permet de savoir si une coordonnées ne dépasse pas les
// limites de la grille
bool is_valid_index(int i, int j, const grid_t *g) {
  int size = g->size;
  return ((i < size && j < size && i >= 0 && j >= 0));
}

// fonction qui assure la deuxième consistence : deux cellues noires ne peuvent
// se toucher (de haut en bas ou de gauche à droite)
static bool is_consistent_b(const grid_t *g) {
  int size = g->size;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if ((g->grid[i][j]).color == BLACK) {
        if (is_valid_index(i + 1, j, g) && (g->grid[i + 1][j]).color == BLACK) {
          return (false);
        } else if (is_valid_index(i, j + 1, g) &&
                   (g->grid[i][j + 1]).color == BLACK) {
          return (false);
        }
      }
    }
  }

  return (true);
}

// fonction qui, à partir de l'indice d'une cellule présente dans une liste
// de coordonnées, renvoie sa liste d'adjaccence de cellules non noires.
// cette fonction pour faire un DFS : la fonction ci-dessous nommée
// is_consistent_c
static coordinates *adjacency_list(coordinates *coordinate_list,
                                   const grid_t *g, int size, int index) {
  coordinates current_cell = coordinate_list[index];
  coordinates *adjacency_list =
      (coordinates *)malloc(size * sizeof(coordinates));
  int i = 0;
  if (is_valid_index(current_cell.x, current_cell.y + 1, g) &&
      (get_color(current_cell.x, current_cell.y + 1, g) == WHITE ||
       get_color(current_cell.x, current_cell.y + 1, g) == GREY)) {
    adjacency_list[i].x = current_cell.x;
    adjacency_list[i].y = current_cell.y + 1;
    i++;
  }
  if (is_valid_index(current_cell.x + 1, current_cell.y, g) &&
      (get_color(current_cell.x + 1, current_cell.y, g) == WHITE ||
       get_color(current_cell.x + 1, current_cell.y, g) == GREY)) {
    adjacency_list[i].x = current_cell.x + 1;
    adjacency_list[i].y = current_cell.y;
    i++;
  }
  if (is_valid_index(current_cell.x, current_cell.y - 1, g) &&
      (get_color(current_cell.x, current_cell.y - 1, g) == WHITE ||
       get_color(current_cell.x, current_cell.y - 1, g) == GREY)) {
    adjacency_list[i].x = current_cell.x;
    adjacency_list[i].y = current_cell.y - 1;
    i++;
  }
  if (is_valid_index(current_cell.x - 1, current_cell.y, g) &&
      (get_color(current_cell.x - 1, current_cell.y, g) == WHITE ||
       get_color(current_cell.x - 1, current_cell.y, g) == GREY)) {
    adjacency_list[i].x = current_cell.x - 1;
    adjacency_list[i].y = current_cell.y;
    i++;
  }
  adjacency_list[i].x = -1; // on rajoute -1 à la liste afin de pouvoir
  adjacency_list[i].y = -1; // boucler dessus dans le DFS
  return (adjacency_list);
}

// fonction qui fait correspondre les coordonées d'une cellule à l'indice
// de la cellule dans la liste de coordonnées
static int index_search(coordinates *coordinate_list, int size, int a, int b) {
  for (int i = 0; i < size; i++) {
    if (coordinate_list[i].x == a && coordinate_list[i].y == b) {
      return i;
    }
  }
  return -1;
}

// fonction qui assure la troisième consistence : il existe un chemin
// reliant toutes les cellules non noires
bool is_consistent_c(const grid_t *g) {
  // On commence par calculer le nombre de case blanche ou grise dans la grille
  int size = 0;
  for (int i = 0; i < g->size; i++) {
    for (int j = 0; j < g->size; j++) {
      if (get_color(i, j, g) == WHITE || get_color(i, j, g) == GREY) {
        size++;
      }
    }
  }
  // On peut maintenant construire la liste des coordonnées des case blanche ou
  // grise La structure utilisée contient les coordonnées d'une cellule ainsi
  // qu'un booléen Ce booléen nous sert à signer les cellule sur lesquels on a
  // passé lors de la suite de la fonction On initialise pour l'instant toutes
  // les cellules à false sauf le premier

  coordinates coordinate_list[size];
  int index = 0;
  for (int k = 0; k < g->size; k++) {
    for (int l = 0; l < g->size; l++) {
      if (get_color(k, l, g) == WHITE || get_color(k, l, g) == GREY) {
        coordinate_list[index].x = k;
        coordinate_list[index].y = l;
        coordinate_list[index].v = false;
        index++;
      }
    }
  }
  coordinate_list[0].v = true;

  coordinates *adjacency_List;
  int compteur = 1;
  while (compteur < size) {

    int compteur_check = compteur;
    for (int index_list = 0; index_list < size; index_list++) {
      if (coordinate_list[index_list].v) {
        adjacency_List = adjacency_list(coordinate_list, g, size, index_list);
        int i = 0;
        while (adjacency_List[i].x != -1) {
          int a = adjacency_List[i].x;
          int b = adjacency_List[i].y;
          int index_correspond = index_search(coordinate_list, size, a, b);
          if (coordinate_list[index_correspond].v == false) {
            coordinate_list[index_correspond].v = true;
            compteur++;
            break;
          }
          i++;
        }
        free(adjacency_List);
      }
    }
    if (compteur == compteur_check) {
      break;
    }
  }
  return (compteur == size);
}

// cette fonction assure la consistence de la grille, en assurant les trois
// contraintes que doit respecter la grille
bool is_consistent(const grid_t *g) {
  return (is_consistent_a(g) && is_consistent_b(g) && is_consistent_c(g));
}

// fonction qui permet de dire lorsque la grille est résolu : il n'y a plus
//  de cellule grise et est consistente
bool is_valid(const grid_t *g) {
  int size = g->size;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if ((g->grid[i][j]).color == GREY) {
        return (false);
      }
    }
  }
  return (is_consistent(g));
}

// la section qui suit correspond à la résolution de grilles

// fonction qui choisie la cellule ayant le plus de copie
// dans sa ligne et sa colonne
// on fait ce choix car il sera alors pertinent de coloriée cette
// cellule en blanc vis-à-vis de l'heuristique sur les case blanches
static void grid_select_choice(grid_t *g, int *i, int *j) {
  int max = 0;
  for (int k = 0; k < g->size; k++) {
    for (int l = 0; l < g->size; l++) {
      if (get_color(k, l, g) == GREY) {
        char x = get_value(k, l, g);
        int compteur = 0;
        for (int m = 0; m < g->size; m++) {
          if (get_value(m, l, g) == x) {
            compteur++;
          }
          if (get_value(k, m, g) == x) {
            compteur++;
          }
          if (max <= compteur) {
            max = compteur;
            *i = k;
            *j = l;
          }
        }
      }
    }
  }
}

// fonction qui permet de copier une grille dans une autre
static void grid_copy(grid_t *gs, grid_t *gd) {
  int size = gs->size;
  grid_allocate(gd, size);
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      gd->grid[i][j] = gs->grid[i][j];
    }
  }
}
// cette première fonction de résolution n'utilise pas de backtracking
// mais uniquement les heuristiques et le choix de mettre en blanc
// la cellule selectionnée et d'appliquer ce procédé en boucle
grid_t *grid_solver2(grid_t *grid) {
  apply_heuristic(grid);
  if (is_valid(grid)) {
    return grid;
  }
  while (is_consistent(grid) && !(is_valid(grid))) {
    int i = 0;
    int j = 0;
    grid_select_choice(grid, &i, &j);
    set_color(i, j, grid, WHITE);
    apply_heuristic(grid);
    if (variables.verbose == true) {
      printf("the grey cell in row %d and column %d has been set in white\n", i,
             j);
    }
  }
  if (is_valid(grid)) {
    if (variables.verbose == true) {
      printf("Here is a solution of the grid\n");
      grid_print(grid, stdout);
    }
    return grid;
  } else {
    if (variables.verbose == true) {
      printf("there is no solution of the grid\n");
      grid_print(grid, stdout);
    }
    return NULL;
  }
}

// les prochaines fonctions servent à définir les résolutions avec
// backtracking

// cette fonction print la solution comme demandé en TP
static void print_solution(grid_t *grid) {
  variables.num_sol++;
  printf("Solution %d\n", variables.num_sol);
  grid_print(grid, variables.FILEout);
}

// cette fonction résoud complètement la grille (elle trouve)
// toutes les solutions. Pour cela elle sélectionne la meilleur
// cellule et créer une grille où elle fait le choix de colorier
// en blanc cette cellule , et créer une autre où elle fait le choix
// complémentaire puis se réappelle dans la fonction
static grid_t *grid_solver_all(grid_t *grid) {
  apply_heuristic(grid);
  if (is_valid(grid)) {
    print_solution(grid);
    grid_free(grid);

  } else if (!(is_consistent(grid))) {
    grid_free(grid);

  } else {

    grid_t *gw = (grid_t *)malloc(sizeof(grid_t));
    grid_t *gb = (grid_t *)malloc(sizeof(grid_t));
    grid_copy(grid, gw);
    grid_copy(grid, gb);

    int i = 0;
    int j = 0;
    grid_select_choice(grid, &i, &j);
    set_color(i, j, gw, WHITE);
    set_color(i, j, gb, BLACK);

    grid_solver_all(gw);
    grid_solver_all(gb);
    free(gw);
    free(gb);
    grid_free(grid);
  }

  return NULL;
}

// cette fonction fait aussi du backtracking et est récursive
// mais s'arrềte dès qu'elle trouve une solution
static grid_t *grid_solver_first(grid_t *grid) {
  apply_heuristic(grid);
  if (is_valid(grid)) {
    return grid;

  } else if (!(is_consistent(grid))) {

    return (grid);

  } else {
    grid_t *gs = (grid_t *)malloc(sizeof(grid_t));

    grid_copy(grid, gs);
    int i = 0;
    int j = 0;
    grid_select_choice(grid, &i, &j);
    set_color(i, j, grid, WHITE);

    if (grid_solver_first(grid) != NULL) {
      grid_free(gs);
      free(gs);
      return grid;
    }
    set_color(i, j, gs, BLACK);
    if (grid_solver_first(gs) != NULL) {
      grid_free(grid);
      free(grid);
      return gs;
    }

    grid_free(grid);
    free(grid);
    grid_free(gs);
    free(gs);
    printf("there is no solution\n");
    return NULL;
  }
}

// finalement, on peut créer cette fonction afin d'appliquer
// grid_solver_all lorsque on est en mode all et grid_solver_first
// sinon. C'est cette fonction qu'on éxecute dans hitori.c
grid_t *grid_solver(grid_t *grid, const mode_t mode) {
  if (mode == MODE_ALL) {
    grid_solver_all(grid);
    if (variables.num_sol != 0) {
      printf("Number of solutions: %d\n", variables.num_sol);
    } else {
      printf("there is no solution\n");
    }
    return NULL;
  }
  if (mode == MODE_FIRST) {
    grid_solver_first(grid);
    if (!(is_valid(grid))) {
      printf("there is no solution\n");
    }
    grid_print(grid, variables.FILEout);
    return (grid);
  }
  return NULL;
}