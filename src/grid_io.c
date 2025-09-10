#include "grid_io.h"

// fonction qui permet de savoir si un caractère est
// significatif ou non
static bool check_char(const char c) {
  char list[] = {'1', '2', '3', '4', '5', '6', '7', '8',
                 '9', 'a', 'b', 'c', 'd', 'e', 'f'};
  int N = 15;
  for (int i = 0; i < N; i++) {
    if (c == list[i]) {
      return true;
    }
  }
  return false;
}

// fonction qui détecte un espace 
static bool check_separator(const char c) { return c == '\t' || c == ' '; }

// fonction qui copie une ligne dans une grille (utile pour le parser)
static void copy_row(grid_t *grid, char *root, int num_line) {
  for (int i = 0; i < grid->size; i++) {
    (grid->grid[num_line][i]).ch = root[i];
  }
}

// fonction qui lit la première ligne significatif du fichier, en déduit
// la taille et garde en mémoire la ligne significatif
static void read_first_row(FILE *grid_file, int *size, char *row) {
  char current_char = '\0';
  *size = 0;
  int i = 0;
  current_char = fgetc(grid_file);
  if (current_char == '#') {
    while (current_char != '\n' && current_char != EOF) {
      current_char = fgetc(grid_file);
    }
    current_char = fgetc(grid_file);
  }
  while (current_char != '\n' && current_char != EOF) {

    if (check_char(current_char)) {
      *size = *size + 1;
      if (*size <= 15) {
        row[i] = current_char;
        i++;

      } else {
        errx(EXIT_FAILURE, "The size of the grid is too big, exit");
        free(row);
      }
    } else if (check_separator(current_char)) {
    }

    current_char = fgetc(grid_file);
  }

  if (*size < 4 && *size > 0) {
    errx(EXIT_FAILURE, "The size of the grid is too low, exit");
    free(row);
  }
}

// fonction qui fait la même chose que la précédente mais pour les lignes
// du fichiers après la première qui est significative
static void read_rows(FILE *grid_file, int size, char *row, int *current_size) {
  int i = 0;
  char current_char = '\0';
  current_char = fgetc(grid_file);
  *current_size = 0;

  while (current_char != '\n' && current_char != EOF) {
    if (check_char(current_char)) {
      *current_size += 1;
      if (*current_size > size) {
        errx(EXIT_FAILURE, "Size of the rows are different, exit");
        free(row);
      }

      else {
        row[i] = current_char;
        i++;
      }
    }

    else if (check_separator(current_char)) {
    }
    current_char = fgetc(grid_file);
  }

  if (*current_size < size && *current_size > 0) {

    errx(EXIT_FAILURE, "Size of the rows are different, exit");
    free(row);
  }
}

// fonction qui parse le fichier en utilisant les deux dernières fonctions
void file_parser(grid_t *grid, FILE *grid_file) {

  int size = 0;
  int current_size = 0;
  char current_row[MAX_GRID_SIZE];
  // char current_row;
  read_first_row(grid_file, &size, current_row);
  grid_allocate(grid,
                size); // memory alocation of the grid since we know his size
  copy_row(grid, current_row, 0);
  int i = 1;
  while (i != -1) {

    read_rows(grid_file, size, current_row, &current_size);
    if (current_size != 0 && i < size) {
      copy_row(grid, current_row,
               i); // fill the grid with all the significant character
    }
    if (current_size != 0 && i >= size) {
      errx(EXIT_FAILURE, "there is too many rows, exit");
    }
    if (i >= size) {
      break;
    }
    i++;
  }
  if (i < size) {
    errx(EXIT_FAILURE, "there is not enaugh row, exit");
  }
  for (int k = 0; k < size; k++) {
    for (int l = 0; l < size; l++) {
      if ((grid->grid[k][l]).ch >= 49 && (grid->grid[k][l]).ch <= 57 &&
          (grid->grid[k][l]).ch > size + 48) {
        errx(EXIT_FAILURE, "some character exceed the size, exit");
      } else if ((grid->grid[k][l]).ch >= 97 && (grid->grid[k][l]).ch <= 102 &&
                 (grid->grid[k][l]).ch > size + 87) {
        errx(EXIT_FAILURE, "some character exceed the size, exit");
      }
    }
  }
}