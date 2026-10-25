#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")"
if ! command -v nasm >/dev/null 2>&1; then
    echo "SKIP: NASM is not installed; install NASM to run Assembly tests." >&2
    exit 2
fi

nasm -felf64 -g -F dwarf word_count.asm -o word_count.o
cc -std=c17 -Wall -Wextra -Wpedantic -g -no-pie \
  test_word_count.c word_count.o -o test_word_count
./test_word_count
rm -f word_count.o test_word_count
