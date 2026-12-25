# Parallel Computing Performance Analysis

## Overview

A C-based Operating Systems project exploring different sequential and parallel computation techniques to evaluate performance, process and thread management, and inter-process communication overhead.

## Implemented Methods

| Method | Source File |
|---|---|
| Serial Computation | serial_compute.c |
| Fork and Binary Files | fork_files.c |
| Fork and POSIX Shared Memory | fork_shared_memory.c |
| POSIX Threads | pthread_compute.c |

## Experimental Environment

- Processor: Intel Core i5-11500H
- CPU: 6 cores / 12 logical processors
- RAM: 16 GB
- Environment: Ubuntu on WSL
- Compiler: GCC 15.2.0
- Input size: 324,311 elements
- Parallel workers: 9

## Experimental Results

| Method | Average Parallel Time | Speedup |
|---|---:|---:|
| Fork + Binary Files | 15.903 ms | 0.978x |
| Fork + Shared Memory | 7.545 ms | 1.547x |
| Pthreads | 5.061 ms | 2.157x |

Speedup is calculated using the corresponding serial elapsed-time baseline for each parallel method.

## Key Findings

- Pthreads achieved the highest measured speedup of 2.157x.
- Shared memory reduced communication overhead by avoiding binary file transfers.
- Binary file communication introduced additional file I/O and process management overhead.
- Increasing the number of workers does not necessarily guarantee better performance.
- All 15 reported parallel experiments passed correctness verification with zero mismatched elements.

## Operating Systems Concepts

- Process creation using fork()
- Process synchronization
- Inter-process communication (IPC)
- POSIX shared memory
- Memory mapping using mmap()
- Multithreading using Pthreads
- Workload distribution
- Binary file operations
- Performance benchmarking

## Compilation

Compile on Linux or WSL:

- Serial: `gcc serial_compute.c -o serial_compute.out -lm`
- Binary files: `gcc fork_files.c -o fork_files.out -lm`
- Shared memory: `gcc fork_shared_memory.c -o fork_shared_memory.out -lm -lrt`
- Pthreads: `gcc pthread_compute.c -o pthread_compute.out -lm -pthread`

## Academic Project

Developed as part of the Operating Systems course to investigate parallel computing, process management, thread management, and performance optimization.

The experimental results are hardware- and workload-dependent.

## Benchmark visualization

![Recorded parallel computing speedup](docs/performance.svg)

## Automated verification

On Linux or WSL, run `python3 -m unittest discover -s tests -v` with GCC installed. Tests compile and execute all four programs, check zero mismatches for all parallel methods, and compare the five displayed results against the independent serial executable. The GitHub Actions workflow also collects new benchmark output as an artifact. Speedup varies with worker count, hardware and load.
