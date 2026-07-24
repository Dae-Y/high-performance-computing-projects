#!/bin/bash --login
#SBATCH --job-name=laplace-multigpu-prof
#SBATCH --account=courses0100-gpu
#SBATCH --ntasks=1
#SBATCH --partition=gpu-dev
#SBATCH --gres=gpu:8
#SBATCH --time=00:15:00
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
echo "Compiling multi-GPU OpenMP code"
srun --export=ALL -u -n 1 make -f makefile.clang clean
srun --export=ALL -u -n 1 make -f makefile.clang

echo
echo "Running multi-GPU code with rocprof"
srun --export=ALL -u -n 1 rocprof --hsa-trace -o multigpu_prof.csv ./laplace 1000

echo
echo "Generated profiling files:"
ls -lt

echo
echo "Copy statistics:"
cat multigpu_prof.copy_stats.csv 2>/dev/null || cat *copy_stats.csv 2>/dev/null || echo "No copy_stats file found"
