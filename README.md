# TP Laboratories — Programming Techniques (PUCP)

A historical archive of laboratory assignments, exam practices, and programming exercises completed during the **Programming Techniques (*Técnicas de Programación*)** course in the 4th semester of my Computer Engineering (*Ingeniería Informática*) degree at **Pontificia Universidad Católica del Perú (PUCP)**.

This repository documents my foundational journey into structured and procedural programming—progressing from basic control flow and file I/O up to dynamic memory allocation, structs, and singly linked lists.

---

## Progression & Topics Covered

The directories inside this repository correspond to weekly laboratory sessions and past exam evaluations (`2024-1`, `2025-2`, `2026-1`) organized chronologically by topic progression:

1. **Control Flow & Modularization (`lab01` – `lab02`)**
   * Iterative and conditional logic, mathematical series, function decomposition, and parameter passing by value and reference.
2. **Text & Binary File Processing (`Lab_02_ArchivosDeTexto`, `lab03`)**
   * Reading, parsing, and formatting structured text datasets using standard C++ file streams (`<fstream>`, `<iomanip>`).
3. **Static Arrays & Matrix Manipulation (`2026-1_Lab04_Arreglos`, `lab04` – `lab05`)**
   * One-dimensional and two-dimensional arrays, searching, sorting algorithms, and index-based data aggregation.
4. **Strings, Pointers & Dynamic Memory (`lab06` – `lab07`)**
   * Pointer arithmetic, C-style strings, dynamic array resizing, and manual heap management (`new` / `delete`).
5. **Composite Data Types (`Laboratorio09-2026-1_Estructura`, `lab09`)**
   * Custom `struct` definitions, nested records, and arrays of structures for modeling real-world entities.
6. **Singly Linked Lists (`lab10_2026-1`)**
   * Node-based dynamic data structures, manual pointer linking, insertion, traversal, and memory cleanup for singly linked lists.

---

## Repository Context

* **Academic Stage:** 4th Semester — Foundational Programming (`C++`)
* **Next Steps:** For more advanced coursework in data structures (BST, AVL), low-level C (`void*`, function pointers), OOP, and Oracle SQL/PL-SQL, see **[`course-projects`](https://github.com/zincronit/course-projects)**.

---

## Build & Run

Each lab folder contains standalone `.cpp` source files (and sample `.txt` input datasets where applicable). To compile and run any laboratory exercise using GCC or Clang:

* `cd <lab-folder>`
* `g++ -Wall -Wextra -std=c++17 main.cpp -o main`
* `./main`

---

## Academic Integrity

This repository is maintained as a personal learning archive from my 4th-semester coursework at PUCP. Current students enrolled in the course should follow university academic integrity policies and avoid copying solutions.
