## Context

See `proposal.md` for background and motivation. The system requires an OpenMPI C implementation of parallel matrix multiplication of square matrices ($N \times N$) partitioned into 2D tiles across a 2D process grid ($q \times q$, where $q = \sqrt{P}$).

## Goals / Non-Goals

**Goals:**
- Implement a clear, concise, and clean C program (`tile_matmul.c`) utilizing MPI.
- Use a 2D Cartesian topology via `MPI_Cart_create` to represent the process grid.
- Distribute tiles of size $(N/q) \times (N/q)$ across processes.
- Implement Cannon's algorithm for tile-based multiplication using circular shifts via `MPI_Cart_shift` and `MPI_Sendrecv_replace`.
- Provide sequential verification on rank 0 for correctness validation.
- Provide a simple Makefile for easy compilation (`mpicc`) and execution (`mpirun`).

**Non-Goals:**
- Non-square matrix dimensions or non-square process counts.
- Heterogeneous tile sizes or complex sparse matrix representations.
- Over-engineered asynchronous non-blocking communications beyond standard clean MPI routines.

## Decisions

### Decision 1: Cannon's Algorithm for Tile Multiplication
- **Rationale**: Cannon's algorithm is the canonical algorithm for 2D tile-based matrix distribution on Cartesian topologies. It requires minimal memory overhead (in-place shifting) and uses standard MPI routines (`MPI_Cart_shift`, `MPI_Sendrecv_replace`).
- **Alternative considered**: Fox's algorithm (requires row-wise broadcast and column-wise shift, which has higher communication overhead and more code) and centralized all-to-all distribution (which does not exploit 2D tile locality).

### Decision 2: Process Grid and Matrix Dimensions
- **Rationale**: Require $P = q^2$ (e.g., 4, 9, 16) and $N$ divisible by $q$ for clean, uniform tile partitioning.
- **Alternative considered**: Block padding for non-divisible dimensions (adds unnecessary complexity to an introductory HPC lab assignment).

### Decision 3: Verification Strategy
- **Rationale**: Rank 0 generates the initial test matrices, distributes the tiles to worker ranks (or computes sequential reference), gathers the computed result tiles from all ranks, and compares results against sequential multiplication with an epsilon tolerance ($10^{-5}$).

## Risks / Trade-offs

- **[Risk] Process count is not a square number ($P \neq q^2$)** → **Mitigation**: Detect this condition at startup using integer square root check (`q * q == size`) and abort with a helpful usage message if invalid.
- **[Risk] Large matrix memory exhaustion** → **Mitigation**: Default to a reasonable matrix size (e.g., $N=4$ or $N=8$ for demonstration/verification, configurable via command-line arguments).
