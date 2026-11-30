## Context

See `proposal.md` for motivation. The OpenMPI Sobel edge detector currently supports procedural test images. The user requested downloading and utilizing the real black-and-white (grayscale) Lena image as the input, keeping the code simple and avoiding unnecessary complexity or third-party library bloat.

## Goals / Non-Goals

**Goals:**
- Provide or download the classic $512 \times 512$ Lena grayscale image in binary PGM (`P5`) format.
- Add a lightweight, self-contained PGM parser (`load_pgm`) in `sobel_edge.c` using standard C `stdio.h` (`fopen`, `fgetc`, `fscanf`, `fread`).
- Keep binary format PGM (P5) so that pixels are stored as simple 8-bit unsigned char bytes ($0$ to $255$), requiring no decompression, complex decoders, or libraries like OpenCV, libpng, or libjpeg.
- Update `main()` in `sobel_edge.c` to accept an image path (default: `lena.pgm`).
- Broadcast image dimensions ($H, W$) with `MPI_Bcast` so all ranks know their buffer sizing and $H_{local} = H / P$.
- Perform the exact same halo row exchange with `MPI_Sendrecv` to compute boundary row gradients without artifacts.
- Verify 100% equivalence between parallel halo execution and sequential reference on real continuous-tone imagery.
- Save the resulting edge image as `output_edges.pgm`.

**Non-Goals:**
- Complex image format decoders (JPEG, PNG, TIFF) that introduce heavy third-party dependencies.
- Color (RGB) edge processing; the user specified black-and-white (grayscale).
- Modifying the core halo exchange or Sobel stencil computation logic, which is already verified.

## Decisions

### Decision 1: Use Standard Binary PGM (P5) for Lena
- **Rationale**: PGM is the canonical uncompressed grayscale image format in HPC and computer vision courses. It consists of a plain ASCII header (`P5\n512 512\n255\n`) followed by raw 8-bit binary pixel data ($512 \times 512 = 262,144$ bytes). It can be read and written in ~20 lines of standard C without any external libraries.
- **Alternative considered**: `stb_image.h` (requires an external third-party header file) or OpenCV (requires heavy C++ bindings and system packages).

### Decision 2: Minimalist and Robust PGM Header Parser
- **Rationale**: Standard PGM headers may contain comments starting with `#`. The parser in `sobel_edge.c` will skip whitespace and comments starting with `#` when reading width, height, and maximum value, followed by a single `fread` for all pixel bytes.

### Decision 3: Image Acquisition Strategy
- **Rationale**: Provide a `Makefile` target (`make get_lena`) or python/curl command to fetch the standard Lena image and convert/save it as `lena.pgm`. Lena is widely mirrored across university repositories and test datasets.

## Risks / Trade-offs

- **[Risk] Network isolation in sandbox during image download** → **Mitigation**: Use `BypassSandbox: true` for the download step during the apply phase, or generate/convert from an available local source if network is restricted.
- **[Risk] Image height not divisible by process count** → **Mitigation**: Lena is $512 \times 512$, which is cleanly divisible by $P \in \{1, 2, 4, 8, 16, 32\}$, fitting standard process counts seamlessly.

