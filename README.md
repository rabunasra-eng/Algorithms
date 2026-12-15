# Course scheduling

Team: Rauofhe Abu Nasra, Amen Abd Alkhader

## Project files

Course.h defines the course structure.
Algorithms.h declares the functions.
Algorithms.cpp implements the algorithms.
main.cpp handles input and output.
tests.cpp contains automated tests.
testdata contains input and output examples.

## Build and run (Windows)

g++ -Wall -Wextra main.cpp Algorithms.cpp -o courses.exe
courses.exe < testdata/sample.in

## Automated tests

g++ -Wall -Wextra tests.cpp Algorithms.cpp -o tests.exe
tests.exe

## Test results

Compiler: GCC 16.2.0
Doctest version: 2.5.0
Test cases: 4 passed, 0 failed
Assertions: 5429 passed, 0 failed
Status: SUCCESS

The main program was also tested with the three supplied examples using GCC 14.2.0.

## Dependency

The official doctest.h header is included in the repository.
