
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define N 324311
#define M 9

double packet1[N];
double packet2[N];
double result_packet1[N];

double get_time(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

int main(void)
{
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

    
    char shm_name[64];

    snprintf(shm_name, sizeof(shm_name),
             "/os_assignment2_%ld", (long)getpid());

    size_t size = N * sizeof(double);

    
    int fd = shm_open(shm_name,
                      O_CREAT | O_EXCL | O_RDWR, 0600);

    if (fd == -1)
    {
        perror("shm_open failed");
        return EXIT_FAILURE;
    }

    
    if (ftruncate(fd, size) == -1)
    {
        perror("ftruncate failed");
        close(fd);
        shm_unlink(shm_name);
        return EXIT_FAILURE;
    }

    
    double *result_packet3 = mmap(
        NULL,
        size,
        PROT_READ | PROT_WRITE,
        MAP_SHARED,
        fd,
        0
    );

    if (result_packet3 == MAP_FAILED)
    {
        perror("mmap failed");
        close(fd);
        shm_unlink(shm_name);
        return EXIT_FAILURE;
    }

    close(fd);

    int created = 0;
    int success = 1;

 
    for (int j = 0; j < M; j++)
    {
        pid_t pid = fork();

        if (pid < 0)
        {
            perror("fork failed");
            success = 0;
            break;
        }

        if (pid == 0)
        {
            
            for (int i = starts[j]; i < ends[j]; i++)
            {
                result_packet3[i] =
                    pow(packet1[i], packet2[i]);
            }

            munmap(result_packet3, size);

            _exit(EXIT_SUCCESS);
        }

        created++;
    }

    
    for (int j = 0; j < created; j++)
    {
        int status;
        pid_t finished;

        do
        {
            finished = wait(&status);
        }
        while (finished == -1 && errno == EINTR);

        if (finished == -1 ||
            !WIFEXITED(status) ||
            WEXITSTATUS(status) != EXIT_SUCCESS)
        {
            fprintf(stderr, "Child process failed\n");
            success = 0;
        }
    }

    
    if (shm_unlink(shm_name) == -1)
    {
        perror("shm_unlink failed");
        success = 0;
    }

    
    double parallel_time = get_time() - parallel_start;

    if (!success)
    {
        munmap(result_packet3, size);
        return EXIT_FAILURE;
    }

    
    int errors = 0;

    for (int i = 0; i < N; i++)
    {
        if (result_packet1[i] != result_packet3[i])
        {
            errors++;
        }
    }

    
    printf("===== Part 3: Fork + Shared Memory =====\n");

    printf("N = %d\n", N);
    printf("M = %d\n", M);

    printf("Shared memory name: %s\n", shm_name);
    printf("Shared memory size: %zu bytes\n", size);

    printf("\nProcess distribution:\n");

    for (int j = 0; j < M; j++)
    {
        printf("Process %d: Elements = %d\n",
               j + 1, ends[j] - starts[j]);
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
               i, result_packet3[i]);
    }

    
    munmap(result_packet3, size);

    return errors == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
