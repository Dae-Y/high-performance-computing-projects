#define MAXITER 1000
#define N 8000

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank, ncpu;
    int i, j, k, l, loop, r, yind;
    int total_pixels, local_n;
    short green, blue;
    float *x = NULL;
    float *y = NULL;
    float *local_x;

    double comp_start, comp_end, comp_time;
    double wait_start, wait_end, wait_time;
    double comm_start, comm_end, comm_time;
    double total_time;

    double *comp_all = NULL;
    double *wait_all = NULL;
    double *comm_all = NULL;
    double *total_all = NULL;

    float complex z, kappa;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &ncpu);

    /* use 10 processes */
    if (ncpu != 10) {
        if (rank == 0) {
            printf("Please run with 10 processes\n");
        }
        MPI_Finalize();
        return 0;
    }

    total_pixels = N * N;
    local_n = total_pixels / ncpu;

    local_x = (float *) malloc(local_n * sizeof(float));
    if (local_x == NULL) {
        printf("Process %d: memory allocation failed\n", rank);
        MPI_Finalize();
        return 0;
    }

    if (rank == 0) {
        x = (float *) malloc(total_pixels * sizeof(float));
        y = (float *) malloc(total_pixels * sizeof(float));

        comp_all  = (double *) malloc(ncpu * sizeof(double));
        wait_all  = (double *) malloc(ncpu * sizeof(double));
        comm_all  = (double *) malloc(ncpu * sizeof(double));
        total_all = (double *) malloc(ncpu * sizeof(double));

        if (x == NULL || y == NULL || comp_all == NULL || wait_all == NULL ||
            comm_all == NULL || total_all == NULL) {
            printf("Process %d: memory allocation failed\n", rank);
            free(local_x);
            MPI_Finalize();
            return 0;
        }
    }

    /* ---------------- computation ---------------- */
    comp_start = MPI_Wtime();

    for (l = 0; l < local_n; l++) {
        loop = rank + l * ncpu;

        i = loop % N;
        j = loop / N;

        kappa = (4.0 * (i - N / 2)) / N + (4.0 * (j - N / 2)) / N * I;

        z = kappa;

        k = 1;
        while ((cabs(z) <= 2) && (k++ < MAXITER)) {
            z = z * z + kappa;
        }

        local_x[l] = log((float)k) / log((float)MAXITER);
    }

    comp_end = MPI_Wtime();
    comp_time = comp_end - comp_start;

    /* ---------------- waiting ---------------- */
    wait_start = MPI_Wtime();
    MPI_Barrier(MPI_COMM_WORLD);
    wait_end = MPI_Wtime();
    wait_time = wait_end - wait_start;

    /* ---------------- communication ---------------- */
    comm_start = MPI_Wtime();

    /* gather into temporary array y */
    MPI_Gather(local_x, local_n, MPI_FLOAT,
               y,       local_n, MPI_FLOAT,
               0, MPI_COMM_WORLD);

    /* reorder on root so x matches serial order */
    if (rank == 0) {
        for (r = 0; r < ncpu; r++) {
            for (l = 0; l < local_n; l++) {
                loop = r + l * ncpu;      /* global index in x */
                yind = r * local_n + l;   /* index in gathered array y */
                x[loop] = y[yind];
            }
        }
    }

    comm_end = MPI_Wtime();
    comm_time = comm_end - comm_start;

    total_time = comp_time + wait_time + comm_time;

    /* gather timing data on root */
    MPI_Gather(&comp_time,  1, MPI_DOUBLE, comp_all,  1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Gather(&wait_time,  1, MPI_DOUBLE, wait_all,  1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Gather(&comm_time,  1, MPI_DOUBLE, comm_all,  1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Gather(&total_time, 1, MPI_DOUBLE, total_all, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        double max_total = 0.0;

        printf("Rank  Computation(s)  Waiting(s)  Communication(s)  Total(s)\n");
        for (r = 0; r < ncpu; r++) {
            printf("%4d  %14.6f  %10.6f  %16.6f  %8.6f\n",
                   r, comp_all[r], wait_all[r], comm_all[r], total_all[r]);

            if (total_all[r] > max_total) {
                max_total = total_all[r];
            }
        }

        printf("Total runtime = %f s\n", max_total);
    }

    /* ---------------- I/O commented out for timing ---------------- */
    /*
    if (rank == 0) {
        FILE *fp;
        printf("Writing mandelbrot.ppm\n");
        fp = fopen("mandelbrot.ppm", "w");
        fprintf(fp, "P6\n%4d %4d\n255\n", N, N);

        for (loop = 0; loop < total_pixels; loop++) {
            if (x[loop] < 0.5) {
                green = (int)(2 * x[loop] * 255);
                fprintf(fp, "%c%c%c", 255 - green, green, 0);
            } else {
                blue = (int)(2 * x[loop] * 255 - 255);
                fprintf(fp, "%c%c%c", 0, 255 - blue, blue);
            }
        }

        fclose(fp);
    }
    */

    free(local_x);

    if (rank == 0) {
        free(x);
        free(y);
        free(comp_all);
        free(wait_all);
        free(comm_all);
        free(total_all);
    }

    MPI_Finalize();
    return 0;
}
