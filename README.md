# High-Performance Computing Projects

A curated collection of parallel-programming projects developed in C and C++
and benchmarked on the [Pawsey Supercomputing Research Centre](https://pawsey.org.au/)
Setonix supercomputer.

The projects explore distributed-memory, shared-memory, and GPU programming
using MPI, OpenMP, HIP, and OpenMP target offloading. They focus not only on
parallel implementation, but also on profiling, correctness validation,
performance measurement, scalability, and load balancing.

## Featured Projects

| Project | Technologies | Focus | Code | Report |
|---|---|---|---|---|
| MPI Mandelbrot | C, MPI | Static block decomposition, dynamic master–worker scheduling, communication, and load balancing | [View project](projects/mpi-mandelbrot/) | [PDF](reports/01-mpi-mandelbrot-report.pdf) |
| OpenMP Game of Life | C, OpenMP, gprof | Serial profiling, cache-aware loop ordering, reductions, correctness, and thread scalability | [View project](projects/openmp-game-of-life/) | [PDF](reports/02-openmp-game-of-life-report.pdf) |
| GPU Game of Life | C/C++, HIP, OpenMP Offloading | GPU kernels, host–device memory management, directive-based offloading, and performance comparison | [View project](projects/gpu-game-of-life/) | [PDF](reports/03-gpu-programming-hip-openmp-report.pdf) |

## Key Areas Demonstrated

- Distributed-memory parallelism with MPI
- Shared-memory multithreading with OpenMP
- Dynamic work scheduling and load balancing
- Serial profiling and cache-aware optimisation
- Explicit GPU programming with HIP
- Directive-based GPU acceleration with OpenMP
- SLURM job submission on a supercomputing environment
- Correctness validation against serial reference implementations
- Runtime, speedup, scalability, and overhead analysis

## Selected Findings

- Static MPI decomposition of the Mandelbrot set produced significant load
  imbalance because central image regions required substantially more computation.
  Dynamic master–worker scheduling distributed work more evenly.
- Correcting the Game of Life loop traversal order improved the serial baseline
  before OpenMP parallelisation by increasing cache locality.
- GPU acceleration became increasingly beneficial as the problem size grew and
  fixed setup, memory-transfer, and kernel-launch costs were amortised.
- In the reported test configuration, the largest Game of Life cases achieved
  approximately 56× speedup using HIP and around 70× using OpenMP target
  offloading.

Performance results are specific to the tested implementations, compiler
environments, input sizes, and Setonix hardware configuration. Full methodology
and results are available in the linked reports.

## Repository Structure

```text
.
├── projects/
│   ├── mpi-mandelbrot/
│   ├── openmp-game-of-life/
│   └── gpu-game-of-life/
├── reports/
│   ├── 01-mpi-mandelbrot-report.pdf
│   ├── 02-openmp-game-of-life-report.pdf
│   └── 03-gpu-programming-hip-openmp-report.pdf
├── workshops/
│   ├── week01/
│   ├── week02/
│   └── ...
├── README.md
└── NOTICE.md
```

The `projects/` directory contains curated assignment implementations and supporting scripts. The `workshops/` directory contains smaller exercises completed throughout the semester.

## Computing Environment

The projects were developed and evaluated using:
- Pawsey Setonix supercomputer
- SLURM workload manager
- GNU, Cray, and ROCm compiler environments
- AMD MI250X GPUs
- C and C++
- MPI, OpenMP, and HIP

The supplied SLURM scripts and Makefiles are intended primarily for an HPC environment and may require modification for other systems.

## Attribution

These projects were completed as coursework for PHYS4004 High Performance Computing at Curtin University.

Some projects build on starter code, Makefiles, and teaching materials supplied by Curtin University and the Pawsey Supercomputing Research Centre. My contributions include the parallel implementations, performance experiments, correctness validation, profiling, analysis, visualisation, and written reports.

Original copyright and licence notices supplied with starter materials are retained where applicable.

## Academic Integrity

This repository is published as a record of completed work and as a technical portfolio. Current students should follow their institution's academic-integrity requirements and should not submit this work, or derived versions of it, as their own assessment.

## Author

**Daehwan Yeo**
Computing Honours student at Curtin.
