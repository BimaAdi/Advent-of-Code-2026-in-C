# /bin/bash
clang -std=c99 -Wall -Wextra -Wpedantic -include stb_ds.h main.c -o main && ./main
