#!/bin/bash --login
#SBATCH --job-name=laplace-rocprof
#SBATCH --account=courses0100-gpu
#SBATCH --ntasks=1
#SBATCH --partition=gpu-dev
#SBATCH --gres=gpu:1
#SBATCH --time=00:15:00
#SBATCH --export=NONE

module purge
module load craype-x86-milan
module load PrgEnv-cray/8.6.0
module load craype-accel-amd-gfx90a

export OMP_TARGET_OFFLOAD=MANDATORY

echo "Compiling C code"
srun --export=ALL -u -n 1 make clean
srun --export=ALL -u -n 1 make

echo
echo "Checking rocprof"
which rocprof || true

echo
echo "Running with rocprof hsa trace"
srun --export=ALL -u -n 1 rocprof --hsa-trace ./laplace 1000

echo
echo "Generated profiling files:"
ls -lt

echo
echo "Copy statistics, if generated:"
cat *copy_stats.csv 2>/dev/null || echo "No copy_stats.csv file found"
