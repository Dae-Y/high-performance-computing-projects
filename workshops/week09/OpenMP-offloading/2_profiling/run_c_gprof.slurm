#!/bin/bash --login
#SBATCH --job-name=laplace-gprof
#SBATCH --account=courses0100
#SBATCH --ntasks=1
#SBATCH --partition=debug
#SBATCH --time=00:15:00
#SBATCH --export=NONE

module purge
module load craype-x86-milan
module load PrgEnv-gnu/8.6.0

echo "Compiling C code with gprof flags"
srun --export=all -u -n 1 make clean
srun --export=all -u -n 1 make laplace

echo
echo "Running C code"
srun --export=all -u -n 1 ./laplace 1000

echo
echo "Generating profiling report for C"
srun --export=all -u -n 1 gprof -lbp laplace gmon.out > analysis_c.txt

echo
echo "Top of profiling report"
head -n 80 analysis_c.txt
