#include <stdio.h>
#include <omp.h>

#define N 10

// two lists (x, y)
float x[N];
float y[N];

// read next index in list (not thread-safe, need critical)
int read_list(float* a, int type) {
    static int idx_x = 0;
    static int idx_y = 0;

    if (type == 0) {
        if (idx_x < N) return idx_x++;
        else return -1;
    } else {
        if (idx_y < N) return idx_y++;
        else return -1;
    }
}

// work function
void work(int index, float* a) {
    if (index >= 0)
        printf("Thread %d working on index %d (value=%.1f)\n",
               omp_get_thread_num(), index, a[index]);
}

int main() {
    // reset list
    for (int i = 0; i < N; i++) {
        x[i] = i * 1.0;
        y[i] = i * 2.0;
    }

    #pragma omp parallel shared(x, y)
    {
        int ix_next, iy_next;

        // -------------------------
        // x list work (critical)
        // -------------------------
        #pragma omp critical(xaxis)
        {
            ix_next = read_list(x, 0);
        }
        work(ix_next, x);

        // -------------------------
        // barrier: all threads wait until x finishes
        // -------------------------
        #pragma omp barrier

        // -------------------------
        // y list work (critical)
        // -------------------------
        #pragma omp critical(yaxis)
        {
            iy_next = read_list(y, 1);
        }
        work(iy_next, y);
    }

    return 0;
}

