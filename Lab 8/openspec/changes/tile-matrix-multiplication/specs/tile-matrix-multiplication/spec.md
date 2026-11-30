## Purpose

Provides a parallel matrix multiplication program using OpenMPI in C with a 2D tile-based (block grid) matrix decomposition for high performance and scalability.

## ADDED Requirements

### Requirement: 2D Grid Topology and Tile Distribution
The system SHALL organize $P$ MPI processes into a 2D Cartesian grid of shape $q \times q$ (where $q = \sqrt{P}$) and partition square $N \times N$ matrices $A$ and $B$ into square tiles of size $(N/q) \times (N/q)$ assigned to each process according to its 2D grid coordinates.

#### Scenario: Valid process grid and matrix dimension
- **WHEN** the program is executed with $P = q^2$ processes and a matrix dimension $N$ divisible by $q$
- **THEN** each process is successfully assigned a sub-matrix block of size $(N/q) \times (N/q)$ for matrices $A$, $B$, and $C$

#### Scenario: Non-square process count error handling
- **WHEN** the program is executed with a process count $P$ that is not a perfect square
- **THEN** the root process SHALL display an error message explaining that the number of processes must be a perfect square, and abort execution cleanly

### Requirement: Parallel Matrix Multiplication Computation
The system SHALL compute the matrix product $C = A \times B$ across the 2D process grid using tile-based communication and local matrix multiplication accumulation.

#### Scenario: Accurate matrix multiplication calculation
- **WHEN** input matrices $A$ and $B$ are multiplied using the parallel tile algorithm
- **THEN** the computed product matrix $C$ SHALL match the mathematically expected result within standard floating-point precision tolerance

### Requirement: Execution Timing and Result Display
The system SHALL record the parallel execution time using `MPI_Wtime` and output the matrix dimension, process grid configuration, elapsed time, and verification status from the root process.

#### Scenario: Program completion and report
- **WHEN** the parallel multiplication finishes
- **THEN** rank 0 SHALL report total execution time in seconds and print whether verification against sequential multiplication passed
