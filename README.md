# Numerical Methods for Engineers I

This repository contains implementations of various numerical methods tasks focused on solving large systems of linear and nonlinear algebraic equations, ordinary differential equations, and partial differential equations, with emphasis on parallel computing tools.

## Course Description

The subject focuses on solving large systems of linear and nonlinear algebraic equations, ordinary differential equations, and partial differential equations. Attention will be primarily focused on the use of existing tools for parallel solving of the above-mentioned problems.

## Tasks Overview

### Task 1: Eigenvalue Problems (LAPACK)

- **Files**: `task1_eig.py`, `task1_lapack_eig.cpp`
- **Description**: Implementation of eigenvalue computation using LAPACK library
- **Focus**: Working with dense matrices and eigenvalue decomposition

### Task 2: Linear System Solving (LAPACK)

- **Files**: `task2_solve.py`, `task2_lapack_solve.cpp`, `task2_solve_lu_decompose.py`, `task2_solve_sparse.py`
- **Description**: Various approaches to solving linear systems using LAPACK
- **Focus**: Dense matrix operations, LU decomposition, performance timing, sparse matrix handling

### Task 3: Sparse Matrix Solving (UMFPACK)

- **Files**: `task3_umfpack_solve.cpp`, `task3_umfpack_solve_timed.cpp`
- **Description**: Direct solving of linear systems with sparse matrices using UMFPACK library
- **Focus**: Efficient handling of sparse matrices, memory optimization

### Task 4: Advanced Numerical Toolkit (PETSc)

- **Files**: `task4_petsc_solve.cpp`, `task4_petsc_solve_timed.cpp`, `task4_solve.py`
- **Description**: Implementation using PETSc toolkit for numerical solutions
- **Focus**: Distributed arrays and matrices, iterative solvers, parallel computing

## Technologies Used

- **LAPACK**: Linear algebra package for dense matrix operations
- **UMFPACK**: Direct solver for sparse linear systems
- **PETSc**: Portable, Extensible Toolkit for Scientific Computation
- **Python**: NumPy for numerical computations
- **C++**: High-performance implementations

## Building and Running

The repository includes build configurations for:

- G++ compiler with LAPACK, OpenBLAS, and UMFPACK libraries
- MPI compiler (mpicxx) with PETSc support

Each task folder contains both Python and C++ implementations for comparison of performance and approaches.
