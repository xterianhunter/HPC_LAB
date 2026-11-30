## Purpose

Provides a parallel implementation of Sobel-filter edge detection in OpenMPI C with 1D slab decomposition and halo (ghost) region exchange to compute edge gradients across process chunk boundaries without distortion or loss of boundary rows.

## ADDED Requirements

### Requirement: 1D Image Decomposition and Halo Buffer Management
The system SHALL divide an image of height $H$ and width $W$ horizontally among $P$ MPI processes into local row chunks of size $H_{local} = H / P$. Each process SHALL allocate an extended local buffer of $(H_{local} + 2) \times W$ elements to accommodate one top halo row and one bottom halo row.

#### Scenario: Uniform row chunk allocation
- **WHEN** the program runs with $P$ processes on an image with height $H$ divisible by $P$
- **THEN** each rank allocates a local buffer with $H_{local} + 2$ rows, with rows $1$ through $H_{local}$ holding local image data, row $0$ allocated for top halo, and row $H_{local}+1$ allocated for bottom halo

#### Scenario: Non-divisible row count validation
- **WHEN** the image height $H$ is not divisible by process count $P$
- **THEN** the root process SHALL display an error or adjust chunks so that all rows are correctly processed, preventing memory out-of-bounds access

### Requirement: Ghost Cell / Halo Row Exchange
The system SHALL exchange boundary rows between adjacent MPI processes using point-to-point communication (`MPI_Sendrecv`):
1. Process $r > 0$ exchanges its top data row with process $r-1$'s bottom halo row.
2. Process $r < P-1$ exchanges its bottom data row with process $r+1$'s top halo row.
3. For global outer borders (rank $0$ top halo and rank $P-1$ bottom halo), the halo rows SHALL be zero-padded.

#### Scenario: Halo exchange with adjacent ranks
- **WHEN** halo exchange is executed
- **THEN** rank $r$ receives valid boundary rows from ranks $r-1$ and $r+1$ without deadlock or data races

#### Scenario: Outer boundary halo handling
- **WHEN** rank $0$ or rank $P-1$ performs halo setup
- **THEN** the global top boundary row (rank $0$ top halo) and global bottom boundary row (rank $P-1$ bottom halo) are set to zero (black border padding)

### Requirement: Parallel Sobel Gradient Computation
The system SHALL apply the $3 \times 3$ Sobel convolution kernels:
$$
G_x = \begin{bmatrix} -1 & 0 & 1 \\ -2 & 0 & 2 \\ -1 & 0 & 1 \end{bmatrix}, \quad
G_y = \begin{bmatrix} -1 & -2 & -1 \\ 0 & 0 & 0 \\ 1 & 2 & 1 \end{bmatrix}
$$
to compute the gradient magnitude $G = \min\left(255, \operatorname{round}\left(\sqrt{G_x^2 + G_y^2}\right)\right)$ for every local pixel $(i, j)$ using the halo-buffered rows.

#### Scenario: Accurate border row edge detection
- **WHEN** Sobel filter is evaluated on local row $1$ (top chunk border) and local row $H_{local}$ (bottom chunk border)
- **THEN** the convolution utilizes the received halo rows, producing identical edge values to a sequential full-image Sobel filter

### Requirement: Master Coordination, Verification, and Timing
The system SHALL have rank 0 generate a procedural test image, distribute chunks to all ranks via `MPI_Scatter` (or `MPI_Scatterv`), gather edge results via `MPI_Gather` (or `MPI_Gatherv`), measure parallel execution time with `MPI_Wtime`, and verify correctness against a sequential baseline.

#### Scenario: Execution summary and correctness verification
- **WHEN** parallel execution completes
- **THEN** rank 0 SHALL verify that the parallel result matches sequential output within allowable rounding tolerance, report whether verification passed, and print elapsed time in seconds

