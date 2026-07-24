#include <stdlib.h>
#include <stdio.h>
#include "hip/hip_runtime.h"

void __hip_check_error(hipError_t err, const char *file, int line){
	if(err != hipSuccess){
        fprintf(stderr, "HIP error (%s:%d): %s\n", file, line, hipGetErrorString(err));
        exit(1);
    }
}


#define HIP_CHECK_ERROR(X)({\
	__hip_check_error((X), __FILE__, __LINE__);\
})



int main(int argc, char** argv){
	int count;			// variable for number of devices
	int device;			// variable for active device id

	HIP_CHECK_ERROR(hipGetDeviceCount(&count));
	printf("\nFound %i devices\n\n", count);

	for (device = 0; device < count; device++){
		HIP_CHECK_ERROR(hipSetDevice(device));

		struct hipDeviceProp_t p;
		HIP_CHECK_ERROR(hipGetDeviceProperties(&p, device));

		printf("Device %i \n", device);
		printf("Name: %s \n", p.name);
		printf("Global memory size (GB): %.2f \n", p.totalGlobalMem / 1e9);
		printf("Compute units: %i\n", p.multiProcessorCount);
        printf("Max threads per block: %i\n", p.maxThreadsPerBlock);
        printf("Thread dimensions: %d, %d, %d \n", p.maxThreadsDim[0], p.maxThreadsDim[1], p.maxThreadsDim[2]);
	}
	
	printf("\n");
	return 0;
}
