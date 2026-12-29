#!/bin/bash
# Silent build script: compiles ep.c + buscador.c into ./buscador
# Usage: ./run.sh                      -> only compiles
#        ./run.sh <arquivo> <lista|arvore> -> compiles and runs the program
cd "$(dirname "$0")" || exit 1

gcc -o buscador ep.c buscador.c >/dev/null 2>&1 || exit 1

if [ $# -gt 0 ]; then
    exec ./buscador "$@"
fi
exit 0
