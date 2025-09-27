#!/bin/bash
echo "Initiating the build...\n"
cmake -B build
echo "Building...\n"
cmake --build build
echo "Running the file...\n"
./build/breakout