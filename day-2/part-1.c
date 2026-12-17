#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#define STB_DS_IMPLEMENTATION
#include "../include/stb_ds.h"

char waypoint[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

int get_waypoint_index(char color) {
  for (int i = 0; i < 6; i++) {
    if (waypoint[i] == color) {
      return i;
    }
  }
  assert(0 && "char waypoint not found");
  return -1;
}

int main(void) {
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
      if (buffer[i] != '\n') {
        arrput(input, buffer[i]);
      }
      i = i + 1;
    }
  }

  int pos = 0;
  int total = 0;
  for (int step = 0; step < arrlen(input); step++) {
    int t = get_waypoint_index(input[step]);
    int distance = (t - pos + 6) % 6;
    if (distance == 0) {
      distance = 6;
    }
    total = total + distance;
    pos = t;
  }

  printf("%d\n", total);
  return 0;
}
