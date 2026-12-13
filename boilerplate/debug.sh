# /bin/bash
clang -std=c99 -Wall -Wextra -Wpedantic -g main.c -o main && lldb ./main

