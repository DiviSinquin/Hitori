#include "generate.h"

// fonction qui transforme un entier en le caractère correspondant dans
// la grille
static char int_to_char(const int x) {
  char tab[] = {'1', '2', '3', '4', '5', '6', '7', '8',
                '9', 'a', 'b', 'c', 'd', 'e', 'f'};
  char c = '0';
  if (x >= 1 && x <= 15) {
    c = tab[x - 1];
  } else {
    errx(EXIT_FAILURE, "the value is out of the bound of grid max grid size");
  }
  return c;
}

//fonction qui génère aléatoirement une grille d'une certaine taille
void grid_generate(grid_t *g) {
  int size = g->size;
  srand(time(NULL));
  int x = 0;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      x = rand() % (size) + 1;
      set_value(i, j, g, int_to_char(x));
    }
  }
}

