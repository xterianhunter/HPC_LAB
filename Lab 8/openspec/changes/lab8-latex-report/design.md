## Context

See `proposal.md` for motivation. The user provided their departmental LaTeX report preamble and header for SVNIT Surat M.Tech CSDS125 and requested generating a complete LaTeX document covering both Lab 8 problems:
1. Parallel Tile Matrix Multiplication (Cannon's Algorithm) in OpenMPI.
2. Parallel Sobel-Filters Based Edge Detection (Halo Region Exchange on Lena) in OpenMPI.

The report must contain:
- Complete C source code for both programs.
- Exact terminal outputs showing PASSED verification.
- Embedded input/output images for the Sobel filter.

## Goals / Non-Goals

**Goals:**
- Exact fidelity to the provided LaTeX geometry, packages, fonts (`newtxtext`), listings styles (`code`, `output`), and `fancyhdr` headers.
- Update the assignment title to:
  `Lab Assignment 8: Parallel Matrix Multiplication and Sobel Edge Detection using OpenMPI`.
- Structure the document into two comprehensive, well-organized sections:
  - **Section 1: Parallel Tile-Based Matrix Multiplication (Cannon's Algorithm)**: Algorithm theory, 2D Cartesian topology, source code listing, and terminal output.
  - **Section 2: Parallel Sobel-Filter Edge Detection with Halo Region**: Filter theory, 1D domain decomposition, ghost cell exchange, source code listing, terminal output, and visual image comparison.
- Generate PNG versions of `lena.pgm` and `output_edges.pgm` so `\includegraphics` works seamlessly with `pdflatex`.
- Ensure clean two-pass or one-pass compilation to `report.pdf`.

**Non-Goals:**
- External citation management (BibTeX not required for a lab submission).
- Omitting or truncating requested source code and output listings.

## Decisions

### Decision 1: Image Format Compatibility
- **Rationale**: `pdflatex` does not support raw Netpbm `.pgm` files directly. Converting `lena.pgm` and `output_edges.pgm` to `.png` (`lena.png`, `output_edges.png`) allows `\includegraphics[width=\linewidth]{...}` to embed them sharply with zero distortion.

### Decision 2: Compact Listings and Visual Layout
- **Rationale**: Using the user's defined `basicstyle=\ttfamily\fontsize{7.2pt}{8.5pt}\selectfont` inside `\lstdefinestyle{code}` allows the complete C files to be presented neatly without excessive vertical sprawling. The terminal output is formatted using `\lstdefinestyle{output}` with a light-gray background.

### Decision 3: Document Title Adaptation
- **Rationale**: The user's template had the header from Lab 7 ("Lab Assignment 7: Task Allocation using CUDA Genetic Algorithm..."). We adapt the assignment title to "Lab Assignment 8: Parallel Matrix Multiplication and Sobel Edge Detection using OpenMPI" while preserving the department, semester, subject, student name (Kishan Sahu), and roll number (P26DS017) exactly as provided.

## Risks / Trade-offs

- **[Risk] Missing TeX packages on system** → **Mitigation**: Verify presence of `pdflatex` on the system during the apply phase. If pdflatex is available, compile to `report.pdf`; the `.tex` file itself is fully self-contained.

