OpenMP 1 
Worksharing constructs, Loop scheduling
---

# **1) Loop Scheduling examples**

## **static scheduling**
```cpp
#pragma omp parallel for schedule(static)
for (int i = 0; i < N; i++)
    C[i] = A[i] + B[i];
```

- Work is divided evenly at the start.  
- Lowest overhead.  
- Bad if each iteration has different cost.


## **dynamic scheduling**
```cpp
#pragma omp parallel for schedule(dynamic, 4)
for (int i = 0; i < N; i++)
    C[i] = heavy_work(i);
```

- Threads grab chunks as they finish.  
- Good load balance for irregular work.  
- Higher overhead.

## **guided scheduling**
```cpp
#pragma omp parallel for schedule(guided)
for (int i = 0; i < N; i++)
    C[i] = heavy_work(i);
```

- Large chunks first, smaller chunks later.  
- Reduces tail imbalance.  
- Good compromise between static and dynamic.


## **runtime scheduling**
```cpp
#pragma omp parallel for schedule(runtime)
for (int i = 0; i < N; i++)
    C[i] = A[i] + B[i];
```

- Scheduling chosen by environment variable:  
  `export OMP_SCHEDULE="dynamic,4"`  
- Useful for tuning without recompiling.


# **2) “Why not parallelize all loops?” example**

```cpp
#pragma omp parallel
{
    #pragma omp for schedule(dynamic, chunk) nowait
    for (int i = 0; i < N; i++)
        C[i] = A[i] + B[i];
}
```

- Creating a parallel region has overhead.  
- Only parallelize loops that are heavy enough.  
- `nowait` avoids unnecessary barriers.


# **3) For loops with objects (C++ containers)**

```cpp
std::vector<MyClass> A(N), B(N), C(N);

#pragma omp parallel for default(none) shared(N, C) private(A, B)
for (int i = 0; i < N; i++) {
    A[i] = MyClass(i);
    B[i] = A[i].NextEvolution();
    C[i] = A[i] * B[i];
}
```

- OpenMP works with C++ objects and STL containers.  
- Each thread gets its own private `A` and `B`.  
- Safe because objects are not shared.


# **4) parallel vs parallel for**

## Wrong (no speedup)
```cpp
#pragma omp parallel
for (int i = 0; i < N; i++)
    C[i] = A[i] + B[i];
```

- All threads run the entire loop → N times repeated.  
- Slower than serial.


## Correct
```cpp
#pragma omp parallel for
for (int i = 0; i < N; i++)
    C[i] = A[i] + B[i];
```

- Loop iterations are divided among threads.  
- Real parallelism.


# **5) Loop Reductions example**

```cpp
double sum = 0.0;

#pragma omp parallel for reduction(+:sum)
for (int i = 0; i < N; i++)
    sum += A[i];
```

- Each thread keeps a private copy of `sum`.  
- Combined at the end using `+`.  
- No need for `nowait` unless inside a larger parallel region.


## Multiple reductions
```cpp
double sum1 = 0, sum2 = 0, prod = 1;

#pragma omp parallel for \
    reduction(+:sum1,sum2) \
    reduction(*:prod)
for (int i = 0; i < N; i++) {
    sum1 += A[i];
    sum2 += B[i];
    prod *= A[i] * B[i];
}
```

# **6) Custom reduction (short version)**

```cpp
#pragma omp declare reduction(vecmax : std::vector<double> : \
    std::transform(omp_in.begin(), omp_in.end(), omp_out.begin(), omp_out.begin(), \
    [](double a, double b){ return std::max(a,b); })) \
    initializer(omp_priv = omp_orig)

#pragma omp parallel for reduction(vecmax:result)
for (int i = 0; i < N; i++)
    result[i] = std::max(A[i], B[i]);
```

- You can define your own reduction operator.  
- Useful for classes or vectors.


# **7) Tasks example**

```cpp
#pragma omp parallel
#pragma omp single
{
    #pragma omp task
    do_work(0);

    #pragma omp task
    do_work(1);

    #pragma omp taskwait
}
```

- `single` ensures only one thread creates tasks.  
- `taskwait` waits for all child tasks.  
- Other threads execute the tasks.


# **8) Recursive tasks short version**

```cpp
Node* Build(int start, int end) {
    if (end - start < 1) return new Node(start);

    int mid = (start + end) / 2;
    Node *L, *R;

    #pragma omp parallel num_threads(2)
    #pragma omp single
    {
        #pragma omp task
        L = Build(start, mid);

        #pragma omp task
        R = Build(mid, end);

        #pragma omp taskwait
    }

    return new Node(L, R);
}
```

- `single` prevents multiple threads from spawning infinite tasks.  
- `taskwait` ensures both subtrees are built before combining.  
- `num_threads(2)` avoids oversubscription.

---

# **9) taskgroup example**

```cpp
#pragma omp taskgroup
{
    #pragma omp task
    work(0);

    #pragma omp task
    work(1);
}
```

- Waits for all tasks inside the group.  
- Stronger than `taskwait` because it includes descendant tasks.

---

# **10) taskloop example**

```cpp
#pragma omp parallel
#pragma omp single
#pragma omp taskloop grainsize(10)
for (int i = 0; i < N; i++)
    C[i] = A[i] + B[i];
```

- Automatically creates tasks for loop chunks.  
- Similar to `parallel for` but more flexible.


# **11) target placeholder**
(Used later for GPU offloading)

```cpp
#pragma omp target
for (int i = 0; i < N; i++)
    C[i] = A[i] + B[i];
```
