# 🏕️ Tents & Trees Puzzle Solver in C

This repository contains a C program that implements a **logic solver** for the classic puzzle **“Tents & Trees.”**  
It was developed as a solution to **Exercise 5.6.1** from the `Code/Week5/TentsTrees` directory of the **Exercises-In-C** course materials.

---

## 🧩 About the Puzzle

**Tents & Trees** is a logic puzzle where you must correctly place tents next to trees on a grid, following these rules:

1. **Pairing:**  
   Each **tent** must be **adjacent (horizontally or vertically)** to at least one **tree**.
2. **One-to-One:**  
   Each **tree** must be paired with **exactly one tent**.
3. **No Touching:**  
   **Tents** cannot touch each other — not even diagonally.
4. **Clues:**  
   The numbers outside the grid indicate how many tents should appear in each **row** and **column**.

### Grid symbols
| Symbol | Meaning   |
|:-------:|:----------|
| `*`     | Tree      |
| `+`     | Tent      |
| `.`     | Grass     |
| (space) | Unknown   |

---

## 🗂️ Project Structure

| File | Description |
|------|--------------|
| **tt.c** | *(Your implementation)* — the main logic of the solver. Implements all functions declared in `tentstrees.h`, including: `inputboard()`, `solve()`, and `board2str()`. |
| **driver.c** | *(Provided)* — contains the `main()` function used to test the solver. |
| **tentstrees.h** | *(Provided)* — defines constants, data structures, and function prototypes. |
| **Makefile** | *(Provided)* — compiles the project into an executable. |

---

## ⚙️ How to Compile

Ensure all files (`tt.c`, `driver.c`, `tentstrees.h`, `Makefile`) are in the same directory.  
Then, compile using:

```bash
make
```

This will produce an executable file (for example, `driver`) as defined in the Makefile.

---

## 🧠 Solving Logic

The solver repeatedly applies **five logical rules** until no further changes occur:

1. **Row/Column Full:**  
   If a row or column already contains the required number of tents, all remaining unknown cells become grass (`.`).
2. **No Adjacent Tree:**  
   Any unknown cell not 4-connected (up, down, left, right) to a tree becomes grass (`.`).
3. **Exact Unknowns Left:**  
   If the number of tents still needed equals the number of unknown cells in a line, all those unknowns become tents (`+`).
4. **No Touching (8-connected):**  
   Any unknown cell 8-connected (including diagonals) to a tent becomes grass (`.`).
5. **Tree with One Unknown Neighbor:**  
   For any tree with no tents nearby and exactly one unknown adjacent cell, that cell becomes a tent (`+`).

These rules are applied iteratively until the board reaches a stable state.  
Finally, the program checks if the board satisfies all puzzle constraints.

---

## 🧾 Example Output

Below is a simplified example of how the board transitions from initial to solved:

```
Initial:                       Solved:
*        *                     * + . . + *
. . . . * .           =>       . . . . * .
. . . . . .                    . . . . + .
```

---

## 🧑‍💻 Author

Developed by **Shen Yujing (Owen Shen)**  
University of Bristol — MSc Computer Science Conversion  
