#!/usr/bin/env python3

import argparse
import os
import multiprocessing as mp

import numpy as np
import h5py


def create_cube(sides=3, length=100):
    """Create a cube of random data."""
    dimensions = np.tile(length, sides)
    cube = np.random.random_sample(dimensions)
    return cube


def write_cube(cube=None, outfile=None):
    """Write a cube to an HDF5 file."""
    with h5py.File(outfile, "w") as hf:
        hf.create_dataset("dataset", data=cube)


def get_default_cores():
    """
    Prefer the number of CPUs requested from SLURM.
    Fall back to multiprocessing.cpu_count() outside SLURM.
    """
    slurm_cpus = os.environ.get("SLURM_CPUS_PER_TASK")
    if slurm_cpus is not None:
        return int(slurm_cpus)
    return mp.cpu_count()


def make_chunks(nrows, nprocs):
    """
    Split row indices into chunks.

    This reduces HDF5 open/read overhead because each worker opens the file
    once per chunk rather than once per row.
    """
    nprocs = max(1, min(nprocs, nrows))
    indices = np.arange(nrows)
    return [chunk for chunk in np.array_split(indices, nprocs) if len(chunk) > 0]


def stats_for_chunk(args):
    """
    Compute mean and standard deviation for a chunk of rows.

    Returns:
        rows: row indices processed
        stats: array with columns [mean, std]
    """
    infile, rows = args

    start = int(rows[0])
    stop = int(rows[-1]) + 1

    with h5py.File(infile, "r") as hf:
        dataset = hf["dataset"]

        # Read a contiguous block of rows.
        # Shape is usually: (chunk_rows, length, length)
        data = np.array(dataset[start:stop])

    # For each row/slice, average over all remaining dimensions.
    axes = tuple(range(1, data.ndim))
    means = np.mean(data, axis=axes)
    stds = np.std(data, axis=axes)

    stats = np.column_stack((means, stds))
    return rows, stats


def calc_stats_parallel(infile=None, nprocs=1):
    """
    Compute mean and standard deviation for all slices in parallel.

    Improvements compared with the original:
    - reads each slice only once
    - calculates mean and std together
    - uses chunks to reduce repeated file opening
    - returns results in the correct row order
    """
    with h5py.File(infile, "r") as hf:
        nrows = hf["dataset"].shape[0]

    chunks = make_chunks(nrows, nprocs)
    jobs = [(infile, chunk) for chunk in chunks]

    final = np.empty((nrows, 2), dtype=float)

    with mp.Pool(processes=min(nprocs, len(chunks))) as pool:
        results = pool.map(stats_for_chunk, jobs)

    for rows, stats in results:
        final[rows, :] = stats

    return final


if __name__ == "__main__":
    parser = argparse.ArgumentParser()

    group1 = parser.add_argument_group("Global options")
    group1.add_argument("--file", dest="filename", type=str, default="data.h5",
                        help="The name of the HDF5 file; default = data.h5")
    group1.add_argument("--cores", dest="cores", default=None, type=int,
                        help="Number of cores to use; default = SLURM_CPUS_PER_TASK or autodetect")

    group2 = parser.add_argument_group("Cube creation options")
    group2.add_argument("--create", dest="create", action="store_true", default=False,
                        help="Create the file")
    group2.add_argument("--sides", dest="sides", type=int, default=3,
                        help="Number of sides of cube")
    group2.add_argument("--length", dest="length", type=int, default=100,
                        help="Length of sides of cube")

    options = parser.parse_args()

    if options.cores is None:
        cores = get_default_cores()
    else:
        cores = options.cores

    if options.create:
        cube = create_cube(options.sides, options.length)
        write_cube(cube, options.filename)
    else:
        stats = calc_stats_parallel(infile=options.filename, nprocs=cores)
        np.savetxt("results_optimised.txt", stats)
