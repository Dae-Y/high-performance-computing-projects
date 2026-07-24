# GPU Programming Assignment Summary

This assignment focuses on porting a serial CPU implementation of Conway’s Game of Life to run on GPUs using two different GPU programming approaches: HIP and OpenMP offloading.

The main goal is to understand how an existing CPU-based program can be adapted so that the most computationally expensive parts are executed on a GPU. The assignment is divided into two exercises.

## Exercise 1: Game of Life with HIP

The first exercise requires implementing a GPU version of the Game of Life using HIP. Starting from the provided serial C implementation, the computational core needs to be moved to the GPU while keeping the existing common support code unchanged.

The implementation must be checked for correctness by comparing the GPU result against the original CPU version. The code should also include basic error checking so that failures in GPU execution or memory operations can be detected.

After implementing the HIP version, the performance of the GPU code must be compared with the original CPU implementation. The assignment asks for execution time, speedup, and the proportion of time spent inside the GPU kernel for several grid sizes.

## Exercise 2: Game of Life with OpenMP GPU Offloading

The second exercise focuses on directive-based GPU programming using OpenMP. Instead of writing explicit GPU kernels as in HIP, the goal is to use OpenMP target directives to offload the main computation to the GPU.

For this part, either the C or Fortran version can be chosen. The implementation should keep the code changes minimal, remain portable, and still run correctly on CPUs when compiled without GPU directive support.

The performance evaluation is similar to the first exercise. The CPU and GPU versions are run for fixed iteration counts and multiple input sizes, then their execution times and speedups are reported.

## Overall Purpose

Overall, this assignment is about learning practical GPU porting techniques on Setonix. It compares two GPU programming styles:

- HIP, which gives more explicit control over GPU kernels and memory management.
- OpenMP offloading, which uses compiler directives to move computation to the GPU with fewer structural code changes.

The final submission includes the modified source directories for both exercises and a short PDF report summarising the implementation, performance results, key findings, and conclusions.
