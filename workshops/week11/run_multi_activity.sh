#!/bin/bash -l
#SBATCH --account=courses0100
#SBATCH --partition=work
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --time=00:30:00
#SBATCH --job-name=multi_python
#SBATCH --export=NONE
#SBATCH --output=multi_activity_%j.out
#SBATCH --error=multi_activity_%j.err

module load python/3.11.6
module load py-numpy/1.26.4
module load py-h5py/3.12.1
module load py-pandas/2.2.2

set -e

USER_NAME=$(whoami)
WORKDIR="/scratch/courses0100/${USER_NAME}/dae0514/week11"

cd "${WORKDIR}"

mkdir -p multi_activity_results
cd multi_activity_results

echo "Running on node: $(hostname)"
echo "Working directory: $(pwd)"
echo "Start time: $(date)"
echo "SLURM_CPUS_PER_TASK: ${SLURM_CPUS_PER_TASK}"
echo

rm -f data_100.h5
rm -f results.txt results_optimised.txt
rm -f original_cores_*.log optimised_cores_*.log
rm -f original_results_cores_*.txt optimised_results_cores_*.txt

echo "Creating HDF5 cube..."
python ../example_multi_original.py --create --length 100 --file data_100.h5

echo
echo "===== Original example_multi_original.py ====="

for c in 1 2 4 8
do
    echo
    echo "Original with ${c} cores"
    rm -f results.txt

    { time python ../example_multi_original.py --file data_100.h5 --cores ${c}; } 2>&1 | tee original_cores_${c}.log

    mv results.txt original_results_cores_${c}.txt
done

echo
echo "===== Optimised example_multi_optimised.py ====="

for c in 1 2 4 8
do
    echo
    echo "Optimised with ${c} cores"
    rm -f results_optimised.txt

    { time python ../example_multi_optimised.py --file data_100.h5 --cores ${c}; } 2>&1 | tee optimised_cores_${c}.log

    mv results_optimised.txt optimised_results_cores_${c}.txt
done

echo
echo "Checking first few rows from original and optimised results..."
echo
echo "Original 8 cores:"
head original_results_cores_8.txt
echo
echo "Optimised 8 cores:"
head optimised_results_cores_8.txt

echo
echo "End time: $(date)"
