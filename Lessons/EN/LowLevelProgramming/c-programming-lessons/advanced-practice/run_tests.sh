#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"
cc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow \
  -g -fsanitize=address,undefined \
  vector_solution.c test_vector.c -o test_vector
./test_vector
rm -f test_vector
