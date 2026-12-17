# /bin/bash

usage() {
  echo "Usage: run|format|debug <filename.c>"
  exit 1
}

case "$1" in 
  "run")  
    clang -std=c99 -Wall -Wextra -Wpedantic $2 -o main && ./main
    ;;
  "format")
    clang-format $2 -i
    ;;
  "debug")
    clang -std=c99 -Wall -Wextra -Wpedantic -g $2 -o main && lldb ./main
    ;;
  *)
    usage
    ;;
esac

