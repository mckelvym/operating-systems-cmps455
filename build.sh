#!/usr/bin/env bash
# Build every project into build/. Needs a C++ compiler and a JDK.
#   ./build.sh            build all
#   ./build.sh clean      remove build/
set -euo pipefail
cd "$(dirname "$0")"
if [ "${1:-}" = clean ]; then rm -rf build; exit 0; fi
mkdir -p build

# Project 1: the shell is C++ in a .c file
c++ -x c++ -o build/simple_sh proj1_shell/simple_sh.c

# Project 2: Java threads (task 1), sleeping barber (task 2), dining philosophers (task 3)
javac -nowarn -d build/proj2_task1 proj2_task1/*.java
javac -nowarn -d build/proj2_task2 -sourcepath proj2_task2 proj2_task2/barbershop/*.java
javac -nowarn -d build/proj2_task3 -sourcepath proj2_task3 \
    proj2_task3/philosophers/*.java proj2_task3/dowork/*.java proj2_task3/dontwork/*.java
cp proj2_task2/gnu/getopt/*.properties build/proj2_task2/gnu/getopt/
cp proj2_task3/gnu/getopt/*.properties build/proj2_task3/gnu/getopt/

# Project 3: file system skeleton (part 1) and file protection (part 2)
javac -nowarn -d build/proj3_task1 proj3_task1/*.java
c++ -o build/file_protection proj3_task2/*.C

echo "Built into build/"
