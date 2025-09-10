#ifndef HITORI_H
#define HITORI_H
#include <err.h>
#include <getopt.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "generate.h"
#include "grid_io.h"
#include "heuristics.h"

enum hitori_mode { SOLVER, GENERATION };

struct parameters{
  bool verbose;
  FILE *output;
  int size;
  bool unique;
  bool all;
  enum hitori_mode mode;
  FILE *FILEout;
  FILE *FILEin;
  int num_sol;
};

extern struct parameters  variables;

#endif /*HITORI_H */
