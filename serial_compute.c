
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 324311
#define M 9

double packet1[N];
double packet2[N];
double result_packet1[N];

int main(void)
{
    
    srand(42);

    for (int i = 0; i < N; i++)
    {
        packet1[i] = ((double)rand() / RAND_MAX) * N;
        packet2[i] = 1.0 + ((double)rand() / RAND_MAX) * 9.0;
    }

    clock_t start = clock();

    
    for (int i = 0; i < N; i++)
    {
        result_packet1[i] = pow(packet1[i], packet2[i]);
    }

    clock_t end = clock();

    double serial_time =
        (double)(end - start) / CLOCKS_PER_SEC;

    printf("===== Part 1: Serial Computation =====\n");
    printf("N = %d\n", N);
    printf("M = %d\n", M);
    printf("Serial execution time: %.9f seconds\n",
           serial_time);

    printf("\nFirst 5 results:\n");

    for (int i = 0; i < 5; i++)
    {
        printf("Result[%d] = %.6e\n",
               i, result_packet1[i]);
    }

    return 0;
}

