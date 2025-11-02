#!/bin/bash

# Exit immediately if a command fails
set -e

echo "Compiling project..."
g++ -std=c++17 -O2 main.cpp functions.cpp trees.cpp map.cpp commands_and_heap.cpp -o main

echo "Compilation successful!"

if [ $# -eq 1 ]; then
    echo "Running with input file: $1"
    ./main < "$1"
else
    echo "Running in interactive mode. Enter commands (type END to quit):"
    ./main
fi