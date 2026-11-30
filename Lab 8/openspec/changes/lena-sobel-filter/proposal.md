## Why

The current parallel Sobel edge detection implementation relies on an internally generated synthetic image (rectangles and circles). While useful for basic verification, real-world continuous-tone benchmark images—such as the classic $512 \times 512$ Lena black-and-white (grayscale) image—provide richer spatial frequency content, intricate textures (hair, hat weave), and subtle gradients. 

Incorporating the real Lena image enables rigorous evaluation of the OpenMPI halo-exchange edge filter on standard HPC computer vision benchmarks while keeping the codebase lightweight, simple, and self-contained without requiring heavy external image processing libraries.

## What Changes

- Download and provide the standard $512 \times 512$ grayscale/black-and-white Lena test image (`lena.pgm`) in the repository.
- Implement a simple, robust PGM reader (`load_pgm`) in `sobel_edge.c` to parse standard binary PGM (P5) files with header metadata (magic number, width, height, max value) and load raw pixel bytes on rank 0.
- Update `sobel_edge.c` to accept an image filename as an optional command-line argument (defaulting to `lena.pgm` if present), dynamically broadcast/scatter dimensions and chunks to all MPI processes, execute halo exchange, compute Sobel filter edges, and save the result to `output_edges.pgm`.
- Provide a fallback to synthetic image generation if no image file is found.
- Update `Makefile` with targets to download `lena.pgm` (e.g. `make get_lena`) and run the filter directly on Lena (`make run_lena`).

## Capabilities

### New Capabilities
- `lena-sobel-filter`: Capability to read, distribute, process with halo exchange, and save edge detection results from real-world grayscale PGM images, specifically the standard Lena $512 \times 512$ benchmark image.

### Modified Capabilities

*(None)*

## Impact

- Affected files: `sobel_edge.c`, `Makefile`, and a new image file `lena.pgm`.
- Dependencies: Standard C and OpenMPI; standard file I/O (`stdio.h`). No external image parsing libraries (OpenCV, libpng) needed.

