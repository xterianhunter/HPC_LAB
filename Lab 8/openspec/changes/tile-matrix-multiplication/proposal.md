## Why

Matrix multiplication is a fundamental computation in high-performance computing, scientific simulations, and linear algebra. Parallelizing matrix multiplication using a 2D tile-based (block grid) distribution across MPI processes achieves better scalability and balanced communication overhead compared to simple 1D row/column slicing. Providing a clean, simple, and self-contained C implementation with OpenMPI allows verification and benchmarking without unnecessary complexity.

## What Changes

- Add a simple C program implementing parallel matrix multiplication with OpenMPI using a 2D tile-based block distribution (e.g. 2D Cartesian grid of processes).
- Each MPI process is assigned a 2D sub-matrix tile (block of rows and columns) of matrices A, B, and C.
- Root process (rank 0) initializes or broadcasts/scatters tiles, and processes compute their local tile product and gather/reduce the result, or perform Cannon's/Fox's/block-broadcast multiplication.
- Include a Makefile or compilation/run instructions to build and execute with `mpicc` and `mpirun`.

## Capabilities

### New Capabilities
- `tile-matrix-multiplication`: Parallel matrix multiplication of square matrices using tile-based matrix distribution across a 2D process grid in OpenMPI C.

### Modified Capabilities

*(None)*

## Impact

- Affected files: New C source file (e.g., `tile_matmul.c` or `main.c`) and build script / Makefile.
- Dependencies: Standard OpenMPI (`mpi.h`, `mpicc`, `mpirun`) and standard C library.
