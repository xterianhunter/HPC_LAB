## Why

Edge detection is a foundational operation in image processing, computer vision, and high-performance computing benchmarks. The Sobel operator approximates spatial gradient magnitudes using two $3 \times 3$ convolution kernels ($G_x$ and $G_y$). 

When parallelizing Sobel filtering across distributed-memory systems with OpenMPI, partitioning an image row-wise across MPI ranks introduces boundaries where the stencil computation requires neighboring pixel rows that reside on adjacent processes. Without halo (ghost) regions, border pixels between process chunks cannot be computed accurately, resulting in missing or distorted boundary edges.

By implementing halo region exchange (ghost cells), each process sends and receives adjacent boundary rows to and from its top and bottom neighbors, enabling seamless, accurate edge calculation across all process partitions. Keeping the code simple, self-contained, and free of extraneous third-party image libraries ensures ease of compilation and understanding for HPC coursework.

## What Changes

- Add a clean, self-contained C program (`sobel_edge.c`) implementing parallel Sobel edge detection with OpenMPI.
- Partition an $H \times W$ grayscale image row-wise across $P$ MPI ranks (1D horizontal slab decomposition).
- Allocate local process buffers with two additional halo rows ($(H_{local} + 2) \times W$) to store top and bottom ghost rows.
- Implement halo row exchange between neighboring ranks using clean, deadlock-free `MPI_Sendrecv` routines.
- Compute horizontal ($G_x$) and vertical ($G_y$) Sobel gradients and gradient magnitude $G = \min(255, \sqrt{G_x^2 + G_y^2})$ on all local image rows.
- Generate a procedural synthetic test image (or load/save via plain ASCII PGM format) on rank 0, scatter chunks to worker processes, and gather the resulting edge image.
- Include execution timing with `MPI_Wtime` and verify correctness against sequential Sobel computation.
- Update `Makefile` with targets to compile (`sobel_edge`) and run (`run_sobel`) with OpenMPI.

## Capabilities

### New Capabilities
- `sobel-edge-detection`: Parallel Sobel-filter edge detection in OpenMPI C utilizing 1D slab decomposition and halo (ghost) row exchange for accurate boundary computation.

### Modified Capabilities

*(None)*

## Impact

- Affected files: New C source file (`sobel_edge.c`) and updated `Makefile`.
- Dependencies: Standard OpenMPI (`mpi.h`, `mpicc`, `mpirun`) and standard C library (`stdio.h`, `stdlib.h`, `math.h`). No external image libraries required.

