# /bin/bash

usage() {
  echo "Usage: run|format|debug"
  exit 1
}

case "$1" in 
  "run")  
    clang -std=c99 -Wall -Wextra -Wpedantic main.c -o main && ./main
    ;;
  "format")
    clang-format ./main.c -i
    ;;
  "debug")
    clang -std=c99 -Wall -Wextra -Wpedantic -g main.c -o main && lldb ./main
    ;;
  *)
    usage
    ;;
esac

