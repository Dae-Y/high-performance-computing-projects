About Task 2 varying chunk-size runtime data

The following timing data were obtained for Task 2 (master-worker) by varying the chunk size and recording the total runtime for each run.

Command used:
cc mandelbrot_Q2_timed.c -lm -o main

for c in 1 10 100 1000 10000 50000 100000 500000 1000000 2000000 4000000 6400000 10000000 20000000 64000000 100000000
do
    t=$(srun -n 11 ./main $c | awk '/Total runtime/ {print $4}')
    echo "$c $t" | tee -a q2_chunksweep.dat
done

Recorded data:
1 69.809957
10 26.730718
100 22.580489
1000 22.327290
10000 22.319667
50000 22.311407
100000 22.317905
500000 22.520604
1000000 23.459043
2000000 29.190304
4000000 55.186211
6400000 78.318220
10000000 120.428390
20000000 199.375327
64000000 222.994498
100000000 223.440309

These data were saved in q2_chunksweep.dat and used to generate the Task 2 runtime-vs-chunk-size graph.