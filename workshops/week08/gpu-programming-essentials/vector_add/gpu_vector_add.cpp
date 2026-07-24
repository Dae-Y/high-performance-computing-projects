#include "hip/hip_runtime.h"
#include <stdio.h>
#include <stdlib.h>

#define NTHREADS 1024   // one block can have at most 1024 threads on this GPU

void __hip_check_error(hipError_t err, const char *file, int line){
    if(err != hipSuccess){
        fprintf(stderr, "HIP error (%s:%d): %s\n", file, line, hipGetErrorString(err));
        exit(1);
    }
}

#define HIP_CHECK_ERROR(X)({\
    __hip_check_error((X), __FILE__, __LINE__);\
})

#define MALLOC_CHECK_ERROR(X)({\
    if ((X) == 0){\
        fprintf(stderr, "Malloc error (%s:%d)\n", __FILE__, __LINE__);\
        exit(1);\
    }\
})

// Returns true if |a - b| <= eps
inline bool compare_float(float a, float b){
    const float eps = 1e-7f;
    if (a > b) return a - b <= eps;
    else return b - a <= eps;
}

// Initialise the vector v of n elements to random values
void init_vec(float *v, int n){
    for(int i = 0; i < n; i++){
        v[i] = rand() % 100 * 0.3234f;
    }
}

// GPU kernel: each thread handles one element
__global__ void vector_add(const float *a, const float *b, float *c, unsigned int n){
    // Global thread index across the whole grid
    unsigned int i = blockIdx.x * blockDim.x + threadIdx.x;

    // Guard against threads whose index is outside the vector length
    if(i < n){
        c[i] = a[i] + b[i];
    }
}

int main(void){
    const unsigned int n = 10000;

    // Allocate host memory (CPU memory)
    float *A = (float*) malloc(n * sizeof(float));
    float *B = (float*) malloc(n * sizeof(float));
    float *C = (float*) malloc(n * sizeof(float));
    MALLOC_CHECK_ERROR(A && B && C);

    // Initialise input vectors on the host
    init_vec(A, n);
    init_vec(B, n);

    // Allocate device memory (GPU memory)
    float *dev_A, *dev_B, *dev_C;
    HIP_CHECK_ERROR(hipMalloc(&dev_A, sizeof(float) * n));
    HIP_CHECK_ERROR(hipMalloc(&dev_B, sizeof(float) * n));
    HIP_CHECK_ERROR(hipMalloc(&dev_C, sizeof(float) * n));

    // Copy input data from host to device
    HIP_CHECK_ERROR(hipMemcpy(dev_A, A, sizeof(float) * n, hipMemcpyHostToDevice));
    HIP_CHECK_ERROR(hipMemcpy(dev_B, B, sizeof(float) * n, hipMemcpyHostToDevice));

    // Number of blocks needed so that every element gets one thread
    unsigned int nblocks = (n + NTHREADS - 1) / NTHREADS;

    // Launch kernel
    vector_add<<<nblocks, NTHREADS>>>(dev_A, dev_B, dev_C, n);

    // Check for launch errors
    HIP_CHECK_ERROR(hipGetLastError());

    // Wait for kernel to finish; runtime errors may only show up here
    HIP_CHECK_ERROR(hipDeviceSynchronize());

    // Copy result back from device to host
    HIP_CHECK_ERROR(hipMemcpy(C, dev_C, sizeof(float) * n, hipMemcpyDeviceToHost));

    // Check the result is correct
    bool sums_equal = true;
    for(unsigned int i = 0; i < n; i++){
        if(!compare_float(C[i], A[i] + B[i])){
            sums_equal = false;
            break;
        }
    }

    // Free device memory
    HIP_CHECK_ERROR(hipFree(dev_A));
    HIP_CHECK_ERROR(hipFree(dev_B));
    HIP_CHECK_ERROR(hipFree(dev_C));

    // Free host memory
    free(A);
    free(B);
    free(C);

    if(sums_equal){
        printf("All good.\n");
        return EXIT_SUCCESS;
    }else{
        fprintf(stderr, "Sum is not correct.\n");
        return EXIT_FAILURE;
    }
}
