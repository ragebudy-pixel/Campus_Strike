#ifndef PLATFORM_H
#define PLATFORM_H

/*
 * Platform helpers (STAGE 13). No raylib dependency: used by the game
 * (perf log) and by the headless benchmark (tests/bench_algos.c).
 *
 *   now_ms()            monotonic wall clock in milliseconds
 *                       Windows: QueryPerformanceCounter
 *                       Linux/POSIX: clock_gettime(CLOCK_MONOTONIC)
 *   platform_rss_bytes  resident memory of this process
 *                       Windows: GetProcessMemoryInfo (WorkingSetSize)
 *                       Linux: VmRSS from /proc/self/status
 */

#include <stdbool.h>
#include <stddef.h>

double now_ms(void);

/* Resident set size in bytes, or -1 if unknown on this platform. */
long long platform_rss_bytes(void);

/* CPU brand string (CPUID on x86, /proc/cpuinfo otherwise). */
bool platform_cpu_name(char *buf, size_t cap);

/* "Windows" / "Linux" / "macOS" / "Unknown". */
const char *platform_os_name(void);

/* First line printed by a shell command (e.g. "gcc --version"). */
bool platform_command_first_line(const char *cmd, char *buf, size_t cap);

/* Creates a directory if it does not exist (one level). */
bool platform_make_dir(const char *path);

/* Local time as "YYYYmmdd_HHMMSS" (file names) or "YYYY-mm-dd HH:MM:SS". */
void platform_timestamp(char *buf, size_t cap, bool for_file_name);

#endif /* PLATFORM_H */
