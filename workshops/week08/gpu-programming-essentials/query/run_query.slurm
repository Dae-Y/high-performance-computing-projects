#!/bin/bash --login
#SBATCH --job-name=hip-query
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --gres=gpu:1
#SBATCH --account=courses0100-gpu
#SBATCH --partition=gpu-dev
#SBATCH --time=00:05:00

module load rocm/6.4.1

hipcc --offload-arch=gfx90a -o query query.cpp
./query
