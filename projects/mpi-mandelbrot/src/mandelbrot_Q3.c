#define MAXITER 1000
#define N 2000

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
    FILE *fp;

    float complex z, kappa;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &ncpu);

    /* same setup as task 1: 10 processes */
    if (ncpu != 10) {
        if (rank == 0) {
            printf("Please run with 10 processes\n");
        }
        MPI_Finalize();
        return 0;
    }

    total_pixels = N * N;

    /* for N=2000 or 8000 with 10 ranks, this divides evenly */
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
        if (x == NULL || y == NULL) {
            printf("Process %d: memory allocation failed\n", rank);
            free(local_x);
            MPI_Finalize();
            return 0;
        }
    }

    /* cyclic partitioning */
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

    /* gather into temporary array y */
    MPI_Gather(local_x, local_n, MPI_FLOAT,
               y,       local_n, MPI_FLOAT,
               0, MPI_COMM_WORLD);

    /* reorder on root so x matches serial array order */
    if (rank == 0) {
        for (r = 0; r < ncpu; r++) {
            for (l = 0; l < local_n; l++) {
                loop = r + l * ncpu;      /* global index in x */
                yind = r * local_n + l;   /* gathered index in y */
                x[loop] = y[yind];
            }
        }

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
        free(x);
        free(y);
    }

    free(local_x);

    MPI_Finalize();
    return 0;
}
