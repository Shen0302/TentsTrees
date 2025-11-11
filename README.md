Tents & Trees Puzzle Solver in C

This repository contains a C program that implements a logic solver for the "Tents & Trees" puzzle.

The code is a solution for Exercise 5.6.1 from the Code/Week5/TentsTrees directory, found in the Exercises-In-C repository.

About the "Tents & Trees" Puzzle

"Tents & Trees" is a logic puzzle where the player must find the correct placement of tents in a grid based on the following rules:

Pairing: Each tent must be adjacent (horizontally or vertically, i.e., 4-connected) to at least one tree.

One-to-One: Each tree must be adjacent to exactly one tent.

No Touching: Tents cannot touch each other, not even diagonally (i.e., 8-connected).

Clues: The numbers outside each row and column indicate the total number of tents that must be in that specific row or column.

Grid character meanings:

* : Tree

+ : Tent

. : Grass

  : Unknown

Project Structure

This project consists of the following files:

tt.c: (Your Implementation) This is the core logic file. It implements the functions defined in tentstrees.h, including:

inputboard(): Parses input strings to populate the game board.

solve(): Applies a series of logic rules to attempt to solve the puzzle.

board2str(): Converts the current game board state back into a string format.

driver.c: (Provided by course) Contains the main function, acting as a driver to run and test the functionality in tt.c.

tentstrees.h: (Provided by course) The header file that defines the board type, constants, and the function prototypes that tt.c must implement.

Makefile: (Provided by course) The Makefile used to compile the entire project.

How to Compile

Ensure all files (tt.c, driver.c, tentstrees.h, Makefile) are in the same directory. Then, from your terminal, run:

make


This will compile and generate an executable file (e.g., driver) as defined in the Makefile.

Implemented Solving Logic

The solve() function attempts to solve the puzzle by repeatedly applying the five specific rules from the exercise:

Rule 1: If a row or column already has its required number of tents, all remaining       (Unknown) cells in that line become . (Grass).

Rule 2: Any       (Unknown) cell that is not 4-connected (adjace) to a tree becomes . (Grass).

Rule 3: If, in a row/column, the number of (tents needed - tents found) equals the number of       (Unknown) cells, all those       (Unknown) cells become + (Tents).

Rule 4: Any       (Unknown) cell that is 8-connected (adjacent, including diagonals) to an existing + (Tent) becomes . (Grass).

Rule 5: For any tree, if it has zero 4-connected + (Tents) and exactly one 4-connected       (Unknown) neighbor, that       (Unknown) cell becomes a + (Tent).

The program applies these rules in a loop until no more changes can be made. Finally, the solve() function checks if the resulting board is in a fully valid and complete state according to all puzzle rules.
