## Purpose

Defines requirements for ingesting, distributing, halo-filtering, and saving output from standard real-world grayscale PGM images (specifically the classic $512 \times 512$ Lena black-and-white benchmark image) using OpenMPI in C.

## ADDED Requirements

### Requirement: Grayscale PGM Image Ingestion
The system SHALL support reading standard binary PGM (P5 format) grayscale images. The loader on rank 0 SHALL parse magic number `P5`, image width $W$, image height $H$, maximum pixel value (up to 255), skip optional comment lines starting with `#`, and read raw 8-bit pixel intensity bytes into a contiguous memory buffer.

#### Scenario: Successful ingestion of Lena benchmark image
- **WHEN** `lena.pgm` (512x512 grayscale PGM) is provided as input
- **THEN** rank 0 reads width 512, height 512, and loads the $512 \times 512 = 262,144$ bytes into memory without error

#### Scenario: Missing or unreadable image file fallback
- **WHEN** the specified image file does not exist or cannot be opened
- **THEN** the system SHALL report a descriptive warning and fall back to procedural synthetic image generation or exit cleanly

### Requirement: Dynamic Dimension Broadcast and Slab Distribution
The system SHALL broadcast image dimensions $H$ and $W$ from rank 0 to all MPI ranks via `MPI_Bcast`, validate that $H$ is divisible by process count $P$, and distribute horizontal row slabs of size $(H/P) \times W$ to each process's active data buffer (rows $1$ through $H/P$).

#### Scenario: Uniform distribution of Lena across P ranks
- **WHEN** the program is executed with $P=4$ processes on $512 \times 512$ `lena.pgm`
- **THEN** each rank receives $H_{local} = 128$ rows and width $W = 512$ pixels

### Requirement: Halo Exchange and Accurate Edge Output on Real Textures
The system SHALL exchange adjacent boundary rows between neighboring processes using `MPI_Sendrecv` to populate the top and bottom halo rows, apply $3 \times 3$ Sobel masks ($G_x, G_y$), gather the resulting edge map on rank 0, and save the filtered image to `output_edges.pgm`.

#### Scenario: Edge detection parity with sequential reference
- **WHEN** the Sobel filter is computed in parallel across distributed ranks on `lena.pgm`
- **THEN** every pixel in the gathered output SHALL match the sequential full-image Sobel output with 100% precision, and the result SHALL be written to `output_edges.pgm`

