#!/bin/bash --login
#SBATCH --job-name=laplace-single-gpu
#SBATCH --account=courses0100-gpu
#SBATCH --ntasks=1
#SBATCH --partition=gpu-dev
#SBATCH --gres=gpu:1
#SBATCH --time=00:10:00
#SBATCH --export=NONE

module purge
module load craype-x86-milan
module load PrgEnv-cray/8.6.0
module load craype-accel-amd-gfx90a

export OMP_TARGET_OFFLOAD=MANDATORY

echo "Loaded modules:"
module list

echo
echo "Compiling single-GPU OpenMP offload version"
srun --export=ALL -u -n 1 make clean
srun --export=ALL -u -n 1 make

echo
echo "Running C code"
srun --export=ALL -u -n 1 ./laplace 1000
