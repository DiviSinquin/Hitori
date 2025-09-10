#ifndef GRID_H
#define GRID_H
#include <err.h>
#include <getopt.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#define MAX_GRID_SIZE 15



typedef enum { BLACK, WHITE, GREY } color_t; // Set the type color

typedef struct { // Every cell has a character and a color
  char ch;
  color_t color;
} cell_t;

typedef struct {
  int size;      // Number of elements in a row
  cell_t **grid; // Pointer to the grid
} grid_t;

typedef struct {
  int x;
  int y;
  bool v; // to sign the visited white or grey cell
} coordinates;


typedef enum {MODE_FIRST, MODE_ALL} mode_t;

void grid_allocate(grid_t *, int);
void grid_free(const grid_t *);
void grid_print(const grid_t *, FILE *);
void set_color(int i, int j, grid_t *g, color_t c);
char get_color(int i, int j, const grid_t *g);
void set_value(int i, int j, grid_t *g, char c);
char get_value(int i, int j, const grid_t *g);
bool is_valid_index(int i, int j, const grid_t *g);
bool is_consistent_c(const grid_t *g);
bool is_consistent(const grid_t *g);
bool is_valid(const grid_t *g);
void apply_heuristic(grid_t *g);
grid_t *grid_solver2(grid_t *grid);
grid_t *grid_solver(grid_t *grid, const mode_t mode);

#endif /*GRID_H */