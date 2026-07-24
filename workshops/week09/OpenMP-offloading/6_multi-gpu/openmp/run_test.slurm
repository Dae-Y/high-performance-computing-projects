#!/bin/bash --login
#SBATCH --job-name=laplace-multigpu-test
#SBATCH --account=courses0100-gpu
#SBATCH --ntasks=1
#SBATCH --partition=gpu-dev
#SBATCH --gres=gpu:8
#SBATCH --time=00:10:00
#SBATCH --export=NONE

module purge
module load rocm/6.3.0
module load craype-accel-amd-gfx90a

export OMP_NUM_THREADS=8
export OMP_TARGET_OFFLOAD=MANDATORY

echo "Loaded modules:"
module list

echo
echo "OMP_NUM_THREADS=${OMP_NUM_THREADS}"

echo
echo "Compiling multi-GPU OpenMP code with clang"
srun --export=ALL -u -n 1 make -f makefile.clang clean
srun --export=ALL -u -n 1 make -f makefile.clang

echo
echo "Running multi-GPU C code"
srun --export=ALL -u -n 1 ./laplace 1000
