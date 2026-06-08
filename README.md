# CS 3130 — Computer Systems & Organization (Spring 2023)

Low-level systems-programming labs in C from UVA's CS 3130, exploring how programs actually run on
hardware: virtual memory, caching, processes, and concurrency. Archived as a reference of my early
systems work.

> 📦 *Archival import (2026): coursework originally written Feb–Apr 2023. Commit dates are backdated to
> that semester. Compiled artifacts (`.o`, executables, static libs) were stripped; C source, headers,
> `Makefile`s, and my writeups are kept.*

## Labs

| Lab | What it implements | Key concepts |
|---|---|---|
| **hw_pagetable** | A multi-level page table for virtual→physical address translation (`page.c`, `mlpt.h`, `config.h`). Includes my own `README` discussing the design and a known deallocation limitation. | Virtual memory, multi-level paging, `posix_memalign` |
| **hw_tlb** | A set-associative Translation Lookaside Buffer (`tlb.c`) sitting in front of the page table. | TLB, set associativity, LRU eviction |
| **hw_timings** | A benchmarking harness (`gettimings.c`) measuring the overhead of system calls and signals at nanosecond precision. | `clock_gettime`, syscalls, signals, measurement |
| **hw_fork** | Process utilities (`fork_run.c`) that capture command output via pipes — both serial and concurrent. | `fork`, `pipe`, `dup2`, `exec`, `waitpid` |
| **hw_warmup** | A prime-checker CLI (`primes.c`) — the intro warmup assignment. | C basics, stdin/argv parsing |
| **life-parallel.c** | A multithreaded Conway's Game of Life using pthreads with barrier synchronization across worker threads. | pthreads, barriers, work partitioning |

## Building

Each lab with a `Makefile` builds with `make` (clang, AddressSanitizer enabled in several). They were
written for a Linux lab environment; some assume a provided board/library API and won't link standalone.

## Notes

- These are course assignments, archived for personal reference rather than as standalone products.
- The `hw_pagetable` `LICENSE`/`ACKNOWLEDGEMENTS` files are from the assignment's provided scaffold.
- The buggy `io_box` shared-memory lab and a compiled-only cache submission were intentionally left out.
