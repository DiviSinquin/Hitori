#include "heuristics.h"

// heuristique 1 : si une cellule est entre (de haut en bas ou
// de gauche à droite) deux cellule de même valeur, alors cette
// cellule est coloriée en blanc
static bool sandwich(grid_t *g) {
  int size = g->size;
  int compteur = 0;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (is_valid_index(i - 1, j, g) && is_valid_index(i + 1, j, g)) {
        if (get_value(i - 1, j, g) == get_value(i + 1, j, g) &&
            get_color(i, j, g) == GREY) {
          set_color(i, j, g, WHITE);
          compteur++;
        }
      }
      if (is_valid_index(i, j - 1, g) && is_valid_index(i, j + 1, g)) {
        if (get_value(i, j - 1, g) == get_value(i, j + 1, g) &&
            get_color(i, j, g) == GREY) {
          set_color(i, j, g, WHITE);
          compteur++;
        }
      }
    }
  }
  return (compteur != 0);
}

// heuristique 2 : si dans la ligne/colonne d'une cellule se trouve d'autres
// cellule de même valeur, alors cette première est coloriée en noire
static bool consecutive(grid_t *g) {
  int size = g->size;
  int compteur = 0;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (is_valid_index(i, j + 1, g)) {
        if (get_value(i, j, g) == get_value(i, j + 1, g)) {
          for (int k = 0; k < size; k++) {
            if (get_value(i, k, g) == get_value(i, j + 1, g) && k != j &&
                k != j + 1 && get_color(i, k, g) == GREY) {
              set_color(i, k, g, BLACK);
              compteur++;
            }
          }
        }
      }
      if (is_valid_index(i + 1, j, g)) {
        if (get_value(i, j, g) == get_value(i + 1, j, g)) {
          for (int l = 0; l < size; l++) {
            if (get_value(l, j, g) == get_value(i + 1, j, g) && l != i &&
                l != i + 1 && get_color(l, j, g) == GREY) {
              set_color(l, j, g, BLACK);
              compteur++;
            }
          }
        }
      }
    }
  }
  return (compteur != 0);
}

// heuristique 3 : si une cellule est noire, alors ses quatres cellules
// adjaccentes sont coloriées en blanc
static bool black(grid_t *g) {
  int compteur = 0;
  int size = g->size;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (get_color(i, j, g) == BLACK) {

        if (is_valid_index(i + 1, j, g) && get_color(i + 1, j, g) == GREY) {
          set_color(i + 1, j, g, WHITE);
          compteur++;
        }
        if (is_valid_index(i - 1, j, g) && get_color(i - 1, j, g) == GREY) {
          set_color(i - 1, j, g, WHITE);
          compteur++;
        }
        if (is_valid_index(i, j + 1, g) && get_color(i, j + 1, g) == GREY) {
          set_color(i, j + 1, g, WHITE);
          compteur++;
        }
        if (is_valid_index(i, j - 1, g) && get_color(i, j - 1, g) == GREY) {
          set_color(i, j - 1, g, WHITE);
          compteur++;
        }
      }
    }
  }
  return (compteur != 0);
}

// heuristiques 4 : si une cellule est blanche, alors dès qu'une cellule de même
// valeur est présente dans sa ligne/colonne, elle est coloriée en noire
static bool white(grid_t *g) {
  int compteur = 0;
  int size = g->size;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (get_color(i, j, g) == WHITE) {
        for (int k = 0; k < size; k++) {
          if (k != j && get_value(i, k, g) == get_value(i, j, g) &&
              get_color(i, k, g) == GREY) {
            set_color(i, k, g, BLACK);
            compteur++;
          }
          if (k != i && get_value(k, j, g) == get_value(i, j, g) &&
              get_color(k, j, g) == GREY) {
            set_color(k, j, g, BLACK);
            compteur++;
          }
        }
      }
    }
  }
  return (compteur != 0);
}

// heuristique 5 : si, en coloriant une cellule grise en noire, on empêche
// la consistence de la grille, alors on colorie en blanc cette cellule,
// sinon, on la laisse en gris
static bool DFS(grid_t *g) {
  int compteur = 0;
  int size = g->size;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (get_color(i, j, g) == GREY) {
        set_color(i, j, g, BLACK);
        if (!(is_consistent_c(g))) {
          set_color(i, j, g, WHITE);
          compteur++;
        } else {
          set_color(i, j, g, GREY);
        }
      }
    }
  }
  return (compteur != 0);
}

// cette fonction applique les heuristiques tant qu'on peut les appliquer
// et tant que la grille est consistente, on s'arrête si la grille est valide.
// cette fonction suffit à résoudre les grilles les plus simples
void apply_heuristic(grid_t *g) {
  while ((sandwich(g) || consecutive(g) || white(g) || black(g) || DFS(g)) &&
         is_consistent(g)) {
    if (is_valid(g)) {
      break;
    }
  }
}