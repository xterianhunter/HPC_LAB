
#include <stdio.h>
#include <omp.h>

#define NUM_THREADS 4
#define ITERS_PER_THREAD 500000

int main() {
    int counter = 0;
    int expected = NUM_THREADS * ITERS_PER_THREAD;

    #pragma omp parallel num_threads(NUM_THREADS)
    {
        for (int i = 0; i < ITERS_PER_THREAD; i++) {

            #pragma omp critical
            {
                counter++;
            }
        }
    }

    printf("--- Critical Section ---\n");
    printf("Threads:  %d\n", NUM_THREADS);
    printf("Expected: %d\n", expected);
    printf("Actual:   %d\n", counter);

    return 0;
}
