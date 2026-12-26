// Shared CPU idle setup for both the interactive menu and the web service.
#pragma once
#include <cerrno>
#include <cstdio>

inline void disable_cpu_idle_states()
{
    // A kernel without cpuidle has no state files; ENOENT ends the scan.
    for (unsigned state = 0;; ++state) {
        char path[80];
        snprintf(path, sizeof path,
                 "/sys/devices/system/cpu/cpu0/cpuidle/state%u/disable", state);
        FILE *f = fopen(path, "w");
        if (!f) {
            if (errno != ENOENT)
                fprintf(stderr, "cannot disable CPU idle state %u: fopen failed (errno %d)\n", state, errno);
            break;
        }
        if (fputs("1\n", f) == EOF)
            fprintf(stderr, "cannot disable CPU idle state %u: write failed\n", state);
        if (fclose(f) != 0)
            fprintf(stderr, "cannot disable CPU idle state %u: close failed\n", state);
    }
}
