# **1) Shared vs Private example**

### **Example**
```cpp
#include <omp.h>
#include <stdio.h>

int main() {
    int shared_var = 0;

    #pragma omp parallel shared(shared_var)
    {
        int private_var = 0;   // each thread has its own copy

        private_var += 1;      // safe
        shared_var += 1;       // data race!
    }

    printf("shared_var = %d\n", shared_var);
    return 0;
}
```

### **Explanation**
- `shared_var` is visible to all threads → updates cause a **data race**.  
- `private_var` is thread-local → safe.  
- By default, most variables are shared unless they are loop indices or declared inside the parallel region.


# **2) Default scope example simplified**

### **caller()**
```cpp
void caller(int *a, int n) {
    int i, j, m = 3;

    #pragma omp parallel for
    for (i = 0; i < n; i++) {
        int k = m;   // private copy
        for (j = 1; j <= 5; j++)
            callee(&a[i], &k, j);
    }
}
```

### **callee()**
```cpp
void callee(int *x, int *y, int z) {
    static int count;   // shared across all threads
    for (int ii = 1; ii < z; ii++)
        *x = *y + z;
}
```

### **Explanation**
- `i` → loop index → private  
- `j` → inner loop index → private  
- `m` → shared  
- `k` → private (declared inside loop)  
- `x`, `y`, `z` → passed by value → private  
- `count` → static → shared (like a global variable)


# **3) Best practice: use `default(none)`**

### **Example**
```cpp
#pragma omp parallel for default(none) shared(a, n) private(i)
for (int i = 0; i < n; i++) {
    a[i] = i * 2;
}
```

### **Explanation**
- Forces you to explicitly declare every variable as shared or private.  
- Prevents accidental data races.  
- Strongly recommended for HPC code.


# **4) Data race example**

### **Bad code (has data races)**
```cpp
int i, *a, sum, counter;
sum = 0;

#pragma omp parallel for \
    default(none) shared(a, counter) firstprivate(sum)
for (i = 0; i < N; i++) {
    a[i] += i;

    // data race: multiple threads update counter
    a[counter++] += 2;

    // sum is private → final result incomplete
    sum += i;
}
```

### **Explanation**
- `counter++` is shared → **data race**  
- `sum` is private → each thread has its own copy → final sum is wrong  
- `a[counter++]` becomes unpredictable


# **5) Fixing the data race (fast version)**

### **Correct version**
```cpp
int sum = 0;
int counter = 0;

#pragma omp parallel default(none) shared(a, counter) reduction(+:sum)
{
    int local_counter = 0;

    #pragma omp for
    for (int i = 0; i < N; i++) {
        a[i] += i;

        // safe: update thread-local counter
        local_counter++;

        sum += i;
    }

    // merge counter safely
    #pragma omp atomic
    counter += local_counter;
}
```

### **Explanation**
- `local_counter` avoids race  
- `atomic` merges safely  
- `sum` uses reduction → correct result  
- No critical section → fast


# **6) Fixing the data race (slow version)**

### **Using critical (not recommended)**
```cpp
#pragma omp critical
counter++;
```

- Safe but slow  
- All threads serialize at the critical region  
- Only use when atomic/reduction is impossible

