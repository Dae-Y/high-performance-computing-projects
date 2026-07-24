#define MAXITER 1000
#define N 2000   /* use 8000 for final run */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <mpi.h>

#define TAG_WORK   1
#define TAG_STOP   2
#define TAG_START  3
#define TAG_DATA   4

int main(int argc, char *argv[]) {
    int rank, ncpu;
    int workers;
    int chunk;
    int total_pixels, num_chunks, padded_total;
    int next_start, active_workers;
    int start, recv_start;
    int i, j, k, l, loop, worker;
    short green, blue;
    float *x = NULL;
    float *local_x;
    FILE *fp;
    MPI_Status status;

    float complex z, kappa;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &ncpu);

    workers = ncpu - 1;
    total_pixels = N * N;

    if (workers < 1) {
        if (rank == 0) {
            printf("Please run with at least 2 processes\n");
        }
        MPI_Finalize();
        return 0;
    }

    chunk = 100000;
    if (argc > 1) {
        chunk = atoi(argv[1]);
        if (chunk < 1) chunk = 1;
    }

    num_chunks = (total_pixels + chunk - 1) / chunk;
    padded_total = num_chunks * chunk;

    local_x = (float *) malloc(chunk * sizeof(float));
    if (local_x == NULL) {
        printf("Process %d: memory allocation failed\n", rank);
        MPI_Finalize();
        return 0;
    }

    if (rank == 0) {
        x = (float *) malloc(total_pixels * sizeof(float));
        if (x == NULL) {
            printf("Master: memory allocation failed\n");
            free(local_x);
            MPI_Finalize();
            return 0;
        }

        next_start = 0;
        active_workers = 0;

        /* initial work dispatch */
        for (worker = 1; worker < ncpu; worker++) {
            if (next_start < padded_total) {
                MPI_Send(&next_start, 1, MPI_INT, worker, TAG_WORK, MPI_COMM_WORLD);
                next_start += chunk;
                active_workers++;
            } else {
                MPI_Send(&next_start, 1, MPI_INT, worker, TAG_STOP, MPI_COMM_WORLD);
            }
        }

        /* receive completed chunks and send new work */
        while (active_workers > 0) {
            MPI_Recv(&recv_start, 1, MPI_INT, MPI_ANY_SOURCE, TAG_START,
                     MPI_COMM_WORLD, &status);

            worker = status.MPI_SOURCE;

            MPI_Recv(local_x, chunk, MPI_FLOAT, worker, TAG_DATA,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            /* copy only valid pixels into global array */
            for (l = 0; l < chunk; l++) {
                loop = recv_start + l;
                if (loop < total_pixels) {
                    x[loop] = local_x[l];
                }
            }

            /* send next chunk or stop */
            if (next_start < padded_total) {
                MPI_Send(&next_start, 1, MPI_INT, worker, TAG_WORK, MPI_COMM_WORLD);
                next_start += chunk;
            } else {
                MPI_Send(&next_start, 1, MPI_INT, worker, TAG_STOP, MPI_COMM_WORLD);
                active_workers--;
            }
        }

        /* write image on master */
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
    }

    else {
        while (1) {
            MPI_Recv(&start, 1, MPI_INT, 0, MPI_ANY_TAG, MPI_COMM_WORLD, &status);

            if (status.MPI_TAG == TAG_STOP) {
                break;
            }

            for (l = 0; l < chunk; l++) {
                loop = start + l;

                if (loop < total_pixels) {
                    i = loop % N;
                    j = loop / N;

                    kappa = (4.0 * (i - N / 2)) / N
                          + (4.0 * (j - N / 2)) / N * I;

                    z = kappa;

                    k = 1;
                    while ((cabs(z) <= 2) && (k++ < MAXITER)) {
                        z = z * z + kappa;
                    }

                    local_x[l] = log((float)k) / log((float)MAXITER);
                } else {
                    local_x[l] = 0.0f;
                }
            }

            MPI_Send(&start, 1, MPI_INT, 0, TAG_START, MPI_COMM_WORLD);
            MPI_Send(local_x, chunk, MPI_FLOAT, 0, TAG_DATA, MPI_COMM_WORLD);
        }
    }

    free(local_x);
    MPI_Finalize();
    return 0;
}
