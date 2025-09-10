#ifndef GENERATE_H
#define GENERATE_h
#include "grid.h"
#include <err.h>
#include <getopt.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "heuristics.h"

void grid_generate(grid_t *g);

#endif /*GENERATE_H */