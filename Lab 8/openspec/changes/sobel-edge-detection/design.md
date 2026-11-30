## Context

See `proposal.md` for background and motivation. The system requires an OpenMPI C implementation of parallel Sobel-filter based edge detection. A key requirement is the use of halo regions (ghost cells) to ensure accurate gradient calculations at process chunk boundaries without artifacting or distortion. The user requested simple, clean code without unnecessary complexity.

## Goals / Non-Goals

**Goals:**
- Implement a clear, concise, and clean C program (`sobel_edge.c`) with OpenMPI.
- Use 1D slab (horizontal row-wise) domain decomposition across $P$ MPI ranks.
- Allocate an extended local buffer of $(H_{local} + 2) \times W$ to accommodate top and bottom halo rows.
- Use deadlock-free `MPI_Sendrecv` calls for exchanging halo rows between adjacent ranks ($r \pm 1$).
- Apply standard $3 \times 3$ Sobel masks ($G_x, G_y$) to compute gradient magnitude $G = \min(255, \sqrt{G_x^2 + G_y^2})$.
- Provide self-contained procedural synthetic image generation (e.g., shapes/borders with known gradients) so no third-party libraries (OpenCV, libpng) are required.
- Optionally output/save image in simple ASCII PGM (Portable Graymap) format for visual verification.
- Provide sequential verification on rank 0 comparing parallel edge output against a full-image sequential run.
- Measure and print parallel execution wall-clock time with `MPI_Wtime`.
- Provide an updated `Makefile` target for easy compilation with `mpicc` and execution with `mpirun`.

**Non-Goals:**
- 2D grid/tile decomposition (adds 4-way halo corner exchange complexity, which is unnecessary for standard aspect ratio row decomposition in this lab).
- Heavy external dependencies (OpenCV, libjpeg, libpng, NetPBM).
- Non-standard arbitrary stencil sizes (e.g. $5 \times 5$ or $7 \times 7$ kernels).
- Multi-threaded hybrid MPI+OpenMP models (keep to clean pure MPI).

## Decisions

### Decision 1: 1D Horizontal Slab Decomposition with 1-Row Halo Buffers
- **Rationale**: 1D horizontal slicing partitions an $H \times W$ image into $H / P$ rows per rank. In C, images are stored in contiguous row-major format, so entire rows are contiguous blocks in memory. This means exchanging a top or bottom halo row is a single contiguous `MPI_Sendrecv` of $W$ bytes/integers, requiring no derived datatypes (`MPI_Type_vector`) or strided copies.
- **Alternative considered**: 2D tile partitioning (requires derived column datatypes and 8-neighbor or 4-neighbor exchanges including diagonal corners; too complex and unnecessary).

### Decision 2: Halo Exchange using `MPI_Sendrecv`
- **Rationale**: Using `MPI_Sendrecv` allows each rank to simultaneously send its boundary row to a neighbor while receiving the neighbor's boundary row into its halo buffer, preventing potential deadlock with blocking sends/receives without requiring complex non-blocking handle management (`MPI_Isend`/`MPI_Irecv`/`MPI_Waitall`).
- **Communication pattern**:
  - Exchange with rank $r - 1$: Send local row $1$ (top active row) to rank $r - 1$, receive into row $0$ (top halo) from rank $r - 1$.
  - Exchange with rank $r + 1$: Send local row $H_{local}$ (bottom active row) to rank $r + 1$, receive into row $H_{local} + 1$ (bottom halo) from rank $r + 1$.
  - Outer boundary ranks ($r=0$ top, $r=P-1$ bottom) use `MPI_PROC_NULL` for non-existent neighbors, or directly zero-pad the halo rows.

### Decision 3: Self-Contained Test Data Generation and Optional PGM Output
- **Rationale**: Students and graders should be able to compile and run with just `make` or `mpicc` and standard OpenMPI without needing external image headers or libraries. Rank 0 procedurally generates a synthetic image (e.g., $512 \times 512$ with geometric box/circle/gradient patterns) that has distinct edges. Writing the output to an ASCII PGM file (`output_edges.pgm`) allows visual inspection with any standard image viewer.
- **Alternative considered**: Hardcoding fixed small arrays (too small to show parallel scaling) or requiring image files via `stb_image` (adds third-party headers).

### Decision 4: Sequential Verification and Timing
- **Rationale**: Rank 0 computes the sequential Sobel filter over the original complete image and compares it element-by-element with the gathered parallel result to verify that halo handling yields 100% numerical parity. Execution time is recorded via `MPI_Wtime`.

## Risks / Trade-offs

- **[Risk] Image height $H$ not evenly divisible by process count $P$** → **Mitigation**: Choose standard default dimensions (e.g., $H=512, W=512$) that are divisible by common process counts (1, 2, 4, 8, 16). Add a sanity check in `main()` to report and gracefully handle or reject indivisible combinations.
- **[Risk] Deadlock during boundary exchange** → **Mitigation**: Use `MPI_Sendrecv` with `MPI_PROC_NULL` for rank 0 top and rank $P-1$ bottom neighbors, which is guaranteed deadlock-free and clean.
- **[Risk] Left and right vertical borders** → **Mitigation**: Handled within the local chunk computation by treating column 0 and column $W-1$ with standard zero boundary padding.

