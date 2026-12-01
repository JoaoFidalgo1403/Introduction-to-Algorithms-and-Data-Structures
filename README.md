# Introduction to Algorithms and Data Structures

Projects for the **Introduction to Algorithms and Data Structures (IAED)** course at Instituto Superior Técnico, 2021/2022.

Both projects are written in **C (ANSI C89)** and together build a command-line **flight management system**: airports, flights and passenger reservations, all driven by one-letter commands read from standard input.

## Course Objectives

- Learn to program in an imperative language (C)
- Learn the basic sorting and searching algorithms
- Choose, build and use elementary data structures
- Design iterative and recursive algorithms to solve problems
- Analyse the complexity of algorithms in order to choose the most efficient ones

## Project 1: Flights Between Airports

A system for defining and querying airports and daily commercial flights, with a simulated system clock.

| Command | Action |
|---|---|
| `a` | Add an airport |
| `l` | List airports (all, in alphabetical order, or the ones given) |
| `v` | Add a flight, or list all flights |
| `p` | List departures from an airport, sorted by date and time |
| `c` | List arrivals at an airport, sorted by date and time |
| `t` | Advance the system date |
| `q` | Quit |

**What it practises:** fixed-size arrays of structs (up to 40 airports and 30,000 flights), input validation with ordered error checks, date and time arithmetic, and comparison-based sorting of airports and flights.

## Project 2: Reservations and Dynamic Memory

Extends Project 1 with passenger reservations and removes the fixed limits, so memory has to be managed by hand.

| Command | Action |
|---|---|
| `r` | Add a reservation, or list a flight's reservations in lexicographic order |
| `e` | Delete every flight with a given code (and its reservations), or a single reservation |

**What it practises:**
- A **singly linked list** of reservations, kept sorted on insertion so listing needs no extra sort
- **Dynamic memory** (`malloc`/`free`) sized to the data, with reservation codes of any length
- Out-of-memory handling: the program prints `No memory`, frees everything it allocated and exits cleanly
- A generic sort that takes a comparison function as a function pointer

## Example

```
$ ./proj2
a LIS Portugal Lisboa
airport LIS
a CDG France Paris
airport CDG
v TP1234 LIS CDG 05-01-2022 08:30 02:15 150
r TP1234 05-01-2022 ABCDEFGHIJ1 3
r TP1234 05-01-2022 AAAAA00000 2
r TP1234 05-01-2022
AAAAA00000 2
ABCDEFGHIJ1 3
```

## Build and Run

Both projects compile with the course's strict flags and no warnings:

```bash
gcc -Wall -Wextra -Werror -ansi -pedantic -o proj1 Project1/Proj1.c
gcc -Wall -Wextra -Werror -ansi -pedantic -o proj2 Project2/Proj2.c

./proj2 < input.txt
```

## Repository Structure

```
Project1/
├── Proj1.c          # Airports and flights
└── enunciado1.pdf   # Project statement (Portuguese)
Project2/
├── Proj2.c          # Reservations, linked list, dynamic memory
└── enunciado2.pdf   # Project statement (Portuguese)
```
