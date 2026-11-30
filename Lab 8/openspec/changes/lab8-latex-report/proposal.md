## Why

Lab 8 coursework requires submitting a formal LaTeX laboratory report documenting the design, implementation, terminal verification logs, and visual comparative results for two High Performance Computing (HPC) parallel programs implemented with OpenMPI in C:
1. **Parallel Tile-Based Matrix Multiplication (Cannon's Algorithm)** using a 2D Cartesian process grid.
2. **Parallel Sobel-Filters Based Edge Detection (Halo Region Exchange)** using 1D slab decomposition on the real $512 \times 512$ grayscale Lena benchmark image.

The user provided their standard SVNIT Surat departmental LaTeX document template and requested a complete, compilable LaTeX report (`report.tex`) incorporating both program implementations, their source code listings, real terminal execution outputs, and input/output images.

## What Changes

- Author a comprehensive, publication-quality LaTeX report (`report.tex`) conforming strictly to the user-provided preamble, typography, and SVNIT header format.
- Document Problem 1: Parallel Matrix Multiplication using Cannon's 2D tile algorithm in OpenMPI, including complete code listing from `tile_matmul.c` and actual terminal execution output.
- Document Problem 2: Parallel Sobel-Filter Edge Detection with Halo Regions in OpenMPI, including complete code listing from `sobel_edge.c`, actual terminal execution log on `lena.pgm`, and side-by-side figures displaying the input Lena image and resulting edge map.
- Convert input and output PGM images (`lena.pgm` and `output_edges.pgm`) to PNG files (`lena.png` and `output_edges.png`) so they can be natively rendered by `pdflatex`.
- Update `Makefile` with a `report` target to compile `report.tex` into `report.pdf`.

## Capabilities

### New Capabilities
- `lab8-latex-report`: Complete LaTeX report for Lab 8 documenting Parallel Tile Matrix Multiplication and Sobel Edge Detection with OpenMPI, with embedded source code, execution logs, and comparative figures.

### Modified Capabilities

*(None)*

## Impact

- Affected files: New LaTeX source file (`report.tex`), converted image assets (`lena.png`, `output_edges.png`), compiled output (`report.pdf`), and updated `Makefile`.
- Dependencies: Standard TeX Live / `pdflatex` distribution, ImageMagick/ffmpeg (for one-time image conversion).

