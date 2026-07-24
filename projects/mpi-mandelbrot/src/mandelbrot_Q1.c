#define MAXITER 1000
#define N 8000

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank, ncpu;
    int i, j, k, loop;
    int rows_per_proc, local_n, local_j, global_j;
    short green, blue;
    float *x = NULL;
    float *local_x;
    FILE *fp;

    float complex z, kappa;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &ncpu);

    /* uses 10 processes */
    if (ncpu != 10) {
        if (rank == 0) {
            printf("Please run with 10 processes\n");
        }
        MPI_Finalize();
        return 0;
    }

    rows_per_proc = N / ncpu;     /* N = 8000, 800 rows each */
    local_n = N * rows_per_proc;  /* number of pixels per process */

    local_x = (float *) malloc(local_n * sizeof(float));
    if (local_x == NULL) {
        printf("Process %d: memory allocation failed\n", rank);
        MPI_Finalize();
        return 0;
    }

    if (rank == 0) {
        x = (float *) malloc(N * N * sizeof(float));
        if (x == NULL) {
            printf("Process %d: memory allocation failed\n", rank);
            free(local_x);
            MPI_Finalize();
            return 0;
        }
    }

    /* each process computes one rectangular strip */
    for (loop = 0; loop < local_n; loop++) {

        /* keep the same 1-D style as mandelbrot2.c */
        i = loop % N;
        local_j = loop / N;
        global_j = rank * rows_per_proc + local_j;

        kappa = (4.0 * (i - N / 2)) / N + (4.0 * (global_j - N / 2)) / N * I;

        z = kappa;

        k = 1;
        while ((cabs(z) <= 2) && (k++ < MAXITER)) {
            z = z * z + kappa;
        }

        local_x[loop] = log((float)k) / log((float)MAXITER);
    }

    /* gather all strips on root */
    MPI_Gather(local_x, local_n, MPI_FLOAT,
               x,       local_n, MPI_FLOAT,
               0, MPI_COMM_WORLD);



    /* root writes the image */
    if (rank == 0) {
        printf("Writing mandelbrot.ppm\n");
        fp = fopen("mandelbrot.ppm", "w");
        fprintf(fp, "P6\n%4d %4d\n255\n", N, N);

        for (loop = 0; loop < N * N; loop++) {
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
    }

    free(local_x);

    MPI_Finalize();
    return 0;
}
