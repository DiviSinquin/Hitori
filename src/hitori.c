#include "hitori.h"

struct parameters variables = {
  verbose : false,
  size : 4,
  all : false,
  unique : false,
  mode : SOLVER,
  FILEout : NULL,
  FILEin : NULL,
  num_sol : 0

};

int main(int argc, char *argv[]) {
  static struct option long_options[] =

      {
          {"help", no_argument, 0, 'h'},
          {"verbose", no_argument, 0, 'v'},
          {"output", required_argument, 0, 'o'},
          {"all", no_argument, 0, 'a'},
          {"unique", no_argument, 0, 'u'},
          {"generate", optional_argument, 0, 'g'},

      };
  int option_index = 0;
  int c;
  do {
    c = getopt_long(argc, argv, "hvo:aug::", long_options, &option_index);

    switch (c) {
    case 'h':
      printf("Usage: hitori [-a|-o FILE|-v|-h] FILE \n");
      printf("hitori -gSIZE [-u|-o FILE|-v|-h] \n");
      printf("Solve or generate hitori grids of size: 3 to 15 \n");
      printf("-a, --all search for all possible solutions \n");
      printf("-gN, --generate[=N] generate a grid of size NxN (default:4) \n");
      printf("-o FILE, --output FILE write output to FILE \n");
      printf("-u, --unique generate a grid with a unique solution \n");
      printf("-v, --verbose verbose output \n");
      printf("-h, --help display this help and exit \n");

      exit(EXIT_SUCCESS);
      break;

    case 'v':
      variables.verbose = true;
      break;

    case 'o':
      variables.FILEout = fopen(optarg, "w");
      if (variables.FILEout == NULL) {
        errx(EXIT_FAILURE, "Couldn't open the file %s , exit", optarg);
      }

      printf("output will be written in %s \n", optarg);
      break;

    case 'a':
      if (variables.mode == GENERATION) {
        errx(EXIT_FAILURE, "invalid option combinaison, exit");
      }
      variables.all = true;
      break;

    case 'u':
      if (variables.mode == SOLVER) {
        errx(EXIT_FAILURE, "invalid option combinaison, exit");
      }
      variables.unique = true;
      break;

    case 'g':
      variables.mode = GENERATION;
      if (variables.all) {
        errx(EXIT_FAILURE, "invalid option combinaison, exit");
      }
      if (variables.FILEout == NULL) {
        variables.FILEout = stdout;
      }
      if (optarg == NULL) {
        grid_t g;
        grid_allocate(&g, variables.size);
        grid_generate(&g);
        grid_print(&g, variables.FILEout);
        grid_free(&g);
      }
      if (optarg != NULL) {
        int s = atoi(optarg);
        if (s <= 2 || s >= 16) {
          errx(EXIT_FAILURE, "invalid size of grid, exit");
        } else {
          variables.size = s;
          grid_t g;
          grid_allocate(&g, s);
          grid_generate(&g);
          grid_print(&g, variables.FILEout);
          grid_free(&g);
          printf("The size of the grid is %d\n", s);
        }
      }
    }
  } while (c != -1);
  if (variables.mode == SOLVER) {
    if (argv[optind] == NULL) {
      errx(EXIT_FAILURE, "No input grid given, exit");
    }
    if (argv[optind + 1] != NULL) {
      errx(EXIT_FAILURE, "There are too much argument, exit");
    }

    char *file_name = argv[optind];
    variables.FILEin = fopen(file_name, "r"); // vérifier que ça renvoi pas rien
    if (variables.FILEin == NULL) {
      errx(EXIT_FAILURE, "Couldn't open the file %s , exit", file_name);
    }
    if (variables.FILEout == NULL) {
      variables.FILEout = stdout;
    }
    grid_t g;
    mode_t mode = MODE_FIRST;
    if (variables.all) {
      mode = MODE_ALL;
      if (variables.verbose) { // debug message
        printf("Start to parse grid file\n");
      }
      file_parser(&g, variables.FILEin);
      if (variables.verbose) { // debug message
        printf("Succeed to parse grid file\n");
      }
      if (variables.verbose) { // debug message
        printf("Start to search for all the solution of the grid\n");
      }
      grid_solver(&g, mode);
    } else if (!(variables.all)) {
      if (variables.verbose) { // debug message
        printf("Start to parse grid file\n");
      }
      file_parser(&g, variables.FILEin);
      if (variables.verbose) { // debug message
        printf("Succeed to parse grid file\n");
      }
      if (variables.verbose) { // debug message
        printf("Start to search for one solution of the grid\n");
      }
      grid_solver(&g, mode);
      grid_free(&g);
    }
    fclose(variables.FILEin);
  }
}
