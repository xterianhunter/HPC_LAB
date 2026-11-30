## Purpose

Defines specifications for the Lab 8 LaTeX report documenting both OpenMPI programs (Cannon's Tile Matrix Multiplication and Halo-based Sobel Edge Detection), complete C listings, real terminal outputs, and comparative visual figures.

## ADDED Requirements

### Requirement: Document Header and Layout Conformance
The LaTeX document SHALL incorporate the user-specified preamble verbatim:
- A4 paper geometry with 1-inch margins.
- `newtxtext`, `newtxmath`, `fancyhdr`, `listings`, `xcolor`, `graphicx`, `float`, `booktabs`.
- Document font size 12pt on 14pt leading.
- Header: Left: "Name: Kishan Sahu", Right: "Enrollment No.: P26DS017".
- Heading: Computer Science and Engineering Department, SVNIT, Surat / M.Tech. I -- Semester I / High Performance Computing (CSDS125) / Lab Assignment 8: Parallel Matrix Multiplication and Sobel Edge Detection using OpenMPI.
- Listings styles: `code` and `output` as specified in the template.

#### Scenario: Clean rendering of SVNIT header and metadata
- **WHEN** the document is compiled with `pdflatex`
- **THEN** the header rule and student metadata (Kishan Sahu, P26DS017) are rendered at the top of each page with correct running headers

### Requirement: Program 1 Documentation (Tile Matrix Multiplication)
The document SHALL describe parallel matrix multiplication via Cannon's algorithm on a 2D process grid ($q \times q$), include the full source code of `tile_matmul.c` formatted under `style=code`, and include the exact terminal execution output formatted under `style=output`.

#### Scenario: Verification log inclusion for tile matrix multiplication
- **WHEN** Program 1 is presented
- **THEN** it displays the $4 \times 4$ matrices $A$ and $B$, the computed matrix $C$, grid layout $2 \times 2$, execution timing, and `Verification: PASSED`

### Requirement: Program 2 Documentation (Sobel Filter with Halo Regions)
The document SHALL describe parallel Sobel edge detection using 1D slab decomposition and halo (ghost) row exchange, include the full source code of `sobel_edge.c` under `style=code`, include the terminal execution output on `lena.pgm` under `style=output`, and display side-by-side images (`lena.png` and `output_edges.png`) with descriptive captions.

#### Scenario: Visual image comparison inclusion
- **WHEN** Program 2 is presented
- **THEN** a side-by-side figure illustrates the original grayscale Lena image and the halo-filtered edge detection output

### Requirement: Buildability
The document SHALL compile without errors or warnings to produce `report.pdf`.

#### Scenario: Compilation via Makefile
- **WHEN** `make report` or `pdflatex report.tex` is executed
- **THEN** a valid `report.pdf` is generated in the workspace root

