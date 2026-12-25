#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define N 324311
#define M 9

double packet1[N];
double packet2[N];
double result_packet1[N];
double result_packet2[N];


double get_time(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

int main(void)
{
    pid_t pids[M];
    int starts[M];
    int ends[M];

   
    srand(42);

    for (int i = 0; i < N; i++)
    {
        packet1[i] = ((double)rand() / RAND_MAX) * N;
        packet2[i] = 1.0 + ((double)rand() / RAND_MAX) * 9.0;
    }

    
    double serial_start = get_time();

    for (int i = 0; i < N; i++)
    {
        result_packet1[i] = pow(packet1[i], packet2[i]);
    }

    double serial_time = get_time() - serial_start;

    
    int chunk = N / M;
    int remainder = N % M;
    int offset = 0;

    for (int j = 0; j < M; j++)
    {
        starts[j] = offset;
        offset += chunk + (j < remainder ? 1 : 0);
        ends[j] = offset;
    }

    
    double parallel_start = get_time();

    
    for (int j = 0; j < M; j++)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork failed");

            for (int k = 0; k < j; k++)
            {
                waitpid(pids[k], NULL, 0);

                char filename[64];
                snprintf(filename, sizeof(filename),
                         "%ld.bin", (long)pids[k]);
                unlink(filename);
            }

            return EXIT_FAILURE;
        }

        if (pid == 0)
        {
          
            char filename[64];

            snprintf(filename, sizeof(filename),
                     "%ld.bin", (long)getpid());

            
            FILE *file = fopen(filename, "wb");

            if (file == NULL)
            {
                perror("fopen failed");
                _exit(EXIT_FAILURE);
            }

            
            for (int i = starts[j]; i < ends[j]; i++)
            {
                double result = pow(packet1[i], packet2[i]);

                if (fwrite(&result, sizeof(double), 1, file) != 1)
                {
                    perror("fwrite failed");
                    fclose(file);
                    _exit(EXIT_FAILURE);
                }
            }

            if (fclose(file) != 0)
                _exit(EXIT_FAILURE);

            _exit(EXIT_SUCCESS);
        }

        
        pids[j] = pid;
    }

    
    int success = 1;

    for (int j = 0; j < M; j++)
    {
        int status;

        if (waitpid(pids[j], &status, 0) == -1 ||
            !WIFEXITED(status) ||
            WEXITSTATUS(status) != EXIT_SUCCESS)
        {
            fprintf(stderr, "Child process failed\n");
            success = 0;
        }
    }

    
    for (int j = 0; j < M; j++)
    {
        char filename[64];

        snprintf(filename, sizeof(filename),
                 "%ld.bin", (long)pids[j]);

        FILE *file = fopen(filename, "rb");

        if (file == NULL)
        {
            perror("fopen failed");
            success = 0;
            continue;
        }

        size_t count = ends[j] - starts[j];

        if (fread(&result_packet2[starts[j]],
                  sizeof(double), count, file) != count)
        {
            fprintf(stderr, "fread failed\n");
            success = 0;
        }

        fclose(file);

        
        unlink(filename);
    }

    
    double parallel_time = get_time() - parallel_start;

    if (!success)
        return EXIT_FAILURE;

    
    int errors = 0;

    for (int i = 0; i < N; i++)
    {
        if (result_packet1[i] != result_packet2[i])
        {
            errors++;
        }
    }

    
    printf("===== Part 2: Fork + Binary Files =====\n");
    printf("N = %d\n", N);
    printf("M = %d\n", M);

    printf("\nProcess distribution:\n");

    for (int j = 0; j < M; j++)
    {
        printf("Process %d: PID = %ld, Elements = %d\n",
               j + 1, (long)pids[j], ends[j] - starts[j]);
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
               i, result_packet2[i]);
    }

    return errors == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

