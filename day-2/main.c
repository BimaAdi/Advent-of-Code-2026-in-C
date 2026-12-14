#include <assert.h>
#include <stdio.h>
#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

char waypoint[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

char get_next_waypoint(char current) {
  int index_way_point = -1;
  int i = 0;
  while (index_way_point == -1 && i < 6) {
    if (waypoint[i] == current) {
      index_way_point = i;
    }
  }

  assert(index_way_point != -1 && "char waypoint not found");
  if (index_way_point + 1 == 6) {
    return waypoint[0];
  }
  return waypoint[index_way_point + 1];
}

int main(void) {
  // Open the file in read mode ("r")
  FILE *fptr = fopen("input.txt", "r");
  if (fptr == NULL) {
    printf("Error: Could not open file.\n");
    return 1;
  }

  // stored char file to input variable
  char *input = NULL;
  char buffer[256];
  while (fgets(buffer, sizeof(buffer), fptr) != NULL) {
    int i = 0;
    while (buffer[i] != '\0') {
      arrput(input, buffer[i]);
      i = i + 1;
    }
  }
 
  // TODO: implemement checking step
  int step = 0;
  char current_waypoint = waypoint[0];
  for (int i = 0; i < arrlen(input); i++) {
    printf("%c", input[i]);
  }

  printf("%d\n", step);
  return 0;
}
