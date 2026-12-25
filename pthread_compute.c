
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>
#include <string.h>

#define N 324311
#define M 9

double packet1[N];
double packet2[N];
double result_packet1[N];
double result_packet4[N];


typedef struct
{
    int start;
    int end;

} ThreadData;


double get_time(void)
{
    struct timespec t;

    clock_gettime(CLOCK_MONOTONIC, &t);

    return t.tv_sec + t.tv_nsec / 1e9;
}


void *compute(void *arg)
{
    ThreadData *data = (ThreadData *)arg;

    for (int i = data->start; i < data->end; i++)
    {
        result_packet4[i] =
            pow(packet1[i], packet2[i]);
    }

    return NULL;
}

int main(void)
{
    pthread_t threads[M];
    ThreadData data[M];

    
    srand(42);

    for (int i = 0; i < N; i++)
    {
        packet1[i] = ((double)rand() / RAND_MAX) * N;

        packet2[i] =
            1.0 + ((double)rand() / RAND_MAX) * 9.0;
    }

    
    double serial_start = get_time();

    for (int i = 0; i < N; i++)
    {
        result_packet1[i] =
            pow(packet1[i], packet2[i]);
    }

    double serial_time = get_time() - serial_start;

    
    int chunk = N / M;
    int remainder = N % M;
    int offset = 0;

    for (int j = 0; j < M; j++)
    {
        data[j].start = offset;

        offset += chunk + (j < remainder ? 1 : 0);

        data[j].end = offset;
    }

    
    double parallel_start = get_time();


    for (int j = 0; j < M; j++)
    {
        int rc = pthread_create(
            &threads[j],
            NULL,
            compute,
            &data[j]
        );

        if (rc != 0)
        {
            fprintf(stderr,
                    "pthread_create failed: %s\n",
                    strerror(rc));

            for (int k = 0; k < j; k++)
            {
                pthread_join(threads[k], NULL);
            }

            return EXIT_FAILURE;
        }
    }

    
    for (int j = 0; j < M; j++)
    {
        int rc = pthread_join(threads[j], NULL);

        if (rc != 0)
        {
            fprintf(stderr,
                    "pthread_join failed: %s\n",
                    strerror(rc));

            return EXIT_FAILURE;
        }
    }

    
    double parallel_time = get_time() - parallel_start;

    
    int errors = 0;

    for (int i = 0; i < N; i++)
    {
        if (result_packet1[i] != result_packet4[i])
        {
            errors++;
        }
    }

    
    printf("===== Part 4: Pthreads =====\n");

    printf("N = %d\n", N);
    printf("M = %d\n", M);

    printf("\nThread distribution:\n");

    for (int j = 0; j < M; j++)
    {
        printf("Thread %d: Elements = %d\n",
               j + 1,
               data[j].end - data[j].start);
    }

    printf("\nSerial execution time: %.9f seconds\n",
           serial_time);

    printf("Parallel execution time: %.9f seconds\n",
           parallel_time);

    printf("Speedup: %.3fx\n",
           serial_time / parallel_time);

    printf("Mismatched elements: %d\n", errors);

    if (errors == 0)
        printf("Verification: PASSED\n");
    else
        printf("Verification: FAILED\n");

    printf("\nFirst 5 results:\n");

    for (int i = 0; i < 5; i++)
    {
        printf("Result[%d] = %.6e\n",
               i, result_packet4[i]);
    }

    return errors == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
