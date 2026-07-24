# OpenMP: Commonly Used Routines

### `int omp_get_max_threads()`
Returns the maximum number of threads available for the next parallel region.

### `int omp_get_num_threads()`
Returns the number of threads in the current team (only valid inside a parallel region).

### `void omp_set_num_threads(int num_threads)`
Sets the number of threads for the next parallel region.  
Must be called **outside** a parallel region.

### `int omp_get_thread_num()`
Returns the thread ID (0 to `omp_get_num_threads()-1`).

### `double omp_get_wtime()`
Returns wall-clock time (seconds).  
Used for timing measurements.

### `int omp_get_max_active_levels()`
Returns the maximum number of nested parallel levels allowed.

### `int omp_get_level()`
Returns the current nesting level of parallel regions.



# OpenMP Environment Variables

### `OMP_NUM_THREADS`
Sets the maximum number of threads.

```bash
export OMP_NUM_THREADS=4
```



### `OMP_PROC_BIND`
Controls thread affinity (placement).

```bash
export OMP_PROC_BIND=close     # keep threads close together
export OMP_PROC_BIND=spread    # spread threads across cores
export OMP_PROC_BIND=master    # bind to master thread’s place
```



### `OMP_SCHEDULE`
Controls loop scheduling policy for `schedule(runtime)`.

```bash
export OMP_SCHEDULE="dynamic,4"
```



### `OMP_PLACES`
Defines where threads may be placed.

```bash
export OMP_PLACES=cores
# or: threads, sockets
```



### `OMP_MAX_ACTIVE_LEVEL`
Maximum number of nested parallel regions.

```bash
export OMP_MAX_ACTIVE_LEVEL=10
```



### `OMP_THREAD_LIMIT`
Maximum number of threads in the whole program.

```bash
export OMP_THREAD_LIMIT=4
```



### `OMP_STACKSIZE`
Sets stack size per thread.

```bash
export OMP_STACKSIZE=32M
```

