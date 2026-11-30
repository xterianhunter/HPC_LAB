## 1. Asset Acquisition and Build Configuration

- [x] 1.1 Download or fetch the standard $512 \times 512$ grayscale Lena image (`lena.pgm`) and add a `get_lena` target to `Makefile`.
- [x] 1.2 Add `run_lena` target to `Makefile` to execute parallel Sobel filtering on `lena.pgm` with `mpirun --oversubscribe -np 4 ./sobel_edge lena.pgm`.

## 2. Core Implementation

- [x] 2.1 Implement lightweight binary PGM (`P5`) reader `load_pgm(const char *filename, int *H, int *W)` in `sobel_edge.c` capable of reading dimensions and raw pixel bytes while ignoring header comments.
- [x] 2.2 Update `main()` in `sobel_edge.c` to accept an image path as `argv[1]` (defaulting to `lena.pgm`), load the image on rank 0, and broadcast dimensions $H, W$ to all ranks via `MPI_Bcast`.
- [x] 2.3 Ensure halo row exchange, Sobel convolution, and verification seamlessly process the dynamic dimensions of `lena.pgm` and write edge-detected output to `output_edges.pgm`.

## 3. Execution and Verification

- [x] 3.1 Execute `sobel_edge` on `lena.pgm` with multiple MPI processes (`mpirun --oversubscribe -np 4 ./sobel_edge lena.pgm`), verify 100% pixel match with sequential reference, and confirm that `output_edges.pgm` accurately highlights the intricate edges of the Lena image.

