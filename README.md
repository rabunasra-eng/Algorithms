# Course scheduling
Team: [fill in all names]

Course.h defines records; Algorithms.h declares functions; Algorithms.cpp implements sorting, scheduling and exhaustive checks; main.cpp handles I/O; tests.cpp contains doctest cases; testdata contains examples.

Download the official doctest header into this directory: https://raw.githubusercontent.com/doctest/doctest/master/doctest/doctest.h
Record its version after downloading.

Build and run:
```
g++ -Wall -Wextra main.cpp Algorithms.cpp -o courses
./courses < testdata/sample.in
 g++ -Wall -Wextra tests.cpp Algorithms.cpp -o tests
./tests
```
The main program was compiled and the three supplied examples matched. The doctest suite still needs to be run after obtaining the header.
g++ (Debian 14.2.0-19) 14.2.0
