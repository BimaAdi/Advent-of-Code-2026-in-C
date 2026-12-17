#include <stdbool.h>
#include <stdio.h>
#define STB_DS_IMPLEMENTATION
#include "../include/stb_ds.h"

void print_grid(char **grid) {
  for (int i = 0; i < arrlen(grid); i++) {
    for (int j = 0; j < arrlen(grid[i]); j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

bool is_square(char **grid, int r, int c, int size, int angle) {
  if (grid[r][c + angle] != '#' || grid[r + angle][c + size] != '#' ||
      grid[r + size - angle][c] != '#' ||
      grid[r + size][c + size - angle] != '#') {
    return false;
  }
  return true;
}

int main(void) {
  // read file
  FILE *fptr = fopen("input.txt", "r");
  if (fptr == NULL) {
    printf("Error: Could not open file.\n");
    return 1;
  }

  char *input = NULL;
  char buffer[256];
  while (fgets(buffer, sizeof(buffer), fptr) != NULL) {
    int i = 0;
    while (buffer[i] != '\0') {
      arrput(input, buffer[i]);
      i = i + 1;
    }
  }

  // restructured it into grid
  char **grid = NULL;
  int i = 0;
  while (i < arrlen(input)) {
    char *row = NULL;
    while (input[i] != '\n') {
      arrput(row, input[i]);
      i = i + 1;
    }
    arrput(grid, row);
    i = i + 1;
  }

  // count the square
  int num_of_square = 0;
  int max_size = 0;
  if (arrlen(grid) > arrlen(grid[0])) {
    max_size = arrlen(grid);
  } else {
    max_size = arrlen(grid[0]);
  }

  for (int row = 0; row < arrlen(grid); row++) {
    for (int col = 0; col < arrlen(grid[row]); col++) {
      for (int size = 1; size <= max_size; size++) {
        for (int angle = 0; angle < size; angle++) {
          if (row + size < arrlen(grid) && col + size < arrlen(grid[row])) {
            if (is_square(grid, row, col, size, angle) == true) {
              num_of_square = num_of_square + 1;
            }
          }
        }
      }
    }
  }

  printf("%d\n", num_of_square);

  // free everything
  fclose(fptr);
  arrfree(grid);
  return 0;
}
