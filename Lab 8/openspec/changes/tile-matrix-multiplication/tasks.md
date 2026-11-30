## 1. Project Setup and Build Configuration

- [x] 1.1 Create `Makefile` with targets for building and cleaning the OpenMPI C matrix multiplication program, verifying compilation with `mpicc`.

## 2. Core Implementation

- [x] 2.1 Implement MPI initialization, 2D Cartesian grid creation via `MPI_Cart_create`, and process count validation in `tile_matmul.c`, verifying graceful exit on non-square process counts.
- [x] 2.2 Implement tile distribution and Cannon's algorithm with circular shifts (`MPI_Cart_shift`, `MPI_Sendrecv_replace`) and local sub-matrix multiplication accumulation in `tile_matmul.c`.
- [x] 2.3 Implement tile collection on rank 0, sequential reference computation for verification, and performance timing with `MPI_Wtime`.

## 3. Execution and Verification

- [ ] 3.1 Run tests with `mpirun -np 4 ./tile_matmul` and verify that the computed matrix matches sequential multiplication and prints execution statistics.
