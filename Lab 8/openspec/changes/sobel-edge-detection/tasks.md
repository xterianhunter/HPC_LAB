## 1. Project Setup and Build Configuration

- [x] 1.1 Update `Makefile` to add build and run targets (`sobel_edge`, `run_sobel`) with OpenMPI compiler flags (`mpicc`, `-O2 -Wall -lm`).

## 2. Core Implementation

- [x] 2.1 Implement MPI initialization, command-line parameter handling (image height $H$ and width $W$), process count divisibility validation, and memory allocation for local image chunk with halo rows ($(H_{local} + 2) \times W$) in `sobel_edge.c`.
- [x] 2.2 Implement procedural synthetic image generation on rank 0, image distribution via `MPI_Scatter`, and boundary halo exchange with adjacent ranks using `MPI_Sendrecv` (with `MPI_PROC_NULL` for boundary ranks).
- [x] 2.3 Implement the Sobel convolution filter ($3 \times 3$ horizontal and vertical kernels) and gradient magnitude calculation over local rows using the top and bottom halo rows.
- [x] 2.4 Implement result collection on rank 0 via `MPI_Gather`, sequential reference calculation, element-by-element verification, and execution timing report using `MPI_Wtime`. Optionally save output to `output_edges.pgm`.

## 3. Execution and Verification

- [x] 3.1 Build `sobel_edge` and execute tests with `mpirun -np 4 ./sobel_edge` across different process counts (e.g., 1, 2, 4), verifying that the halo exchange produces identical output to sequential computation and reporting performance metrics.

