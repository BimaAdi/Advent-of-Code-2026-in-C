#include <stdio.h>
#include <stdlib.h>
#define STB_DS_IMPLEMENTATION
#include "../include/stb_ds.h"

#define MAX_NUMBERS 3000

struct Pair {
  long key;
  int value;
};

// Sort by frequency (value) descending
int cmp_freq_desc(const void *a, const void *b) {
  const struct Pair *pa = a;
  const struct Pair *pb = b;
  if (pa->value != pb->value) {
    return pb->value - pa->value;
  }
  return (pa->key > pb->key) - (pa->key < pb->key);
}

// Sort by frequency (value) ascending
int cmp_freq_asc(const void *a, const void *b) {
  const struct Pair *pa = a;
  const struct Pair *pb = b;
  if (pa->value != pb->value) {
    return pa->value - pb->value;
  }
  return (pa->key < pb->key) - (pa->key > pb->key);
}

int main(void) {
  // Open the file in read mode ("r")
  FILE *fptr = fopen("input.txt", "r");
  if (fptr == NULL) {
    printf("Error: Could not open file.\n");
    return 1;
  }

  // convert char to arr long
  long *numbers = NULL;
  char buffer[256];
  while (fgets(buffer, sizeof(buffer), fptr) != NULL) {
    arrput(numbers, strtol(buffer, NULL, 10));
  }

  // count the frequency
  struct {
    long key;
    int value;
  } *numbers_freq = NULL;
  for (int i = 0; i < arrlen(numbers); i++) {
    int freq = hmget(numbers_freq, numbers[i]);
    hmput(numbers_freq, numbers[i], freq + 1);
  }

  // sorting by frequency (value)
  //   - descending (first part)
  //   - ascending (second part)
  struct Pair *sorted_numbers = NULL;
  for (int i = 0; i < hmlen(numbers_freq); i++) {
    struct Pair p = {numbers_freq[i].key, numbers_freq[i].value};
    arrput(sorted_numbers, p);
  }
  // if most common
  // qsort(sorted_numbers, arrlen(sorted_numbers), sizeof(struct Pair),
  // cmp_freq_desc);
  //
  // if less common
  qsort(sorted_numbers, arrlen(sorted_numbers), sizeof(struct Pair),
        cmp_freq_asc);

  // then get top 3 and multiplied them
  long results = 1;
  for (int i = 0; i < 3; i++) {
    results = results * sorted_numbers[i].key;
  }
  printf("%ld\n", results);

  // Free everything
  fclose(fptr);
  arrfree(numbers);
  hmfree(numbers_freq);
  arrfree(sorted_numbers);

  return 0;
}
