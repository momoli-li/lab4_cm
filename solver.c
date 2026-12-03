/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"


void solve(void)
{
    int b = 0, s = 0, E = 0;
    int policy = POLICY_LRU;
    int write_allocate;
    int i, n, all_hit, trial;
    int miss_first = 0, miss_second = 0;
    uint32_t stride;

    /* Step 1: Determine block offset bits b */
    cache_flush();
    cache_load(0);

    while (b < 8 && cache_load((uint32_t)1u << b)) {
        b++;
    }

    /* Step 2: Determine associativity E */
    stride = (uint32_t)1u << (b + 9);

    for (n = 1; n <= 17; n++) {
        cache_flush();

        for (i = 0; i < n; i++) {
            cache_load((uint32_t)i * stride);
        }

        all_hit = 1;

        for (i = 0; i < n; i++) {
            if (!cache_load((uint32_t)i * stride)) {
                all_hit = 0;
            }
        }

        if (!all_hit) {
            E = n - 1;
            break;
        }
    }

    /* Step 3: Determine set index bits s */
    for (s = 1; s <= 9; s++) {
        stride = (uint32_t)1u << (b + s);

        cache_flush();

        for (i = 0; i <= E; i++) {
            cache_load((uint32_t)i * stride);
        }

        all_hit = 1;

        for (i = 0; i <= E; i++) {
            if (!cache_load((uint32_t)i * stride)) {
                all_hit = 0;
            }
        }

        if (!all_hit) {
            break;
        }
    }

    /* Step 4: Determine write-allocate policy */
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    /* Step 5: Determine replacement policy */
    if (E > 1) {
        stride = (uint32_t)1u << (b + s);

        for (trial = 0; trial < 128; trial++) {

            /* Probe whether the first block survives */
            cache_flush();

            for (i = 0; i < E; i++) {
                cache_load((uint32_t)i * stride);
            }

            cache_load(0);
            cache_load((uint32_t)E * stride);

            if (!cache_load(0)) {
                miss_first++;
            }

            /* Probe whether the second block survives */
            cache_flush();

            for (i = 0; i < E; i++) {
                cache_load((uint32_t)i * stride);
            }

            cache_load(0);
            cache_load((uint32_t)E * stride);

            if (!cache_load(stride)) {
                miss_second++;
            }
        }

        if (miss_first == 0 && miss_second == 128) {
            policy = POLICY_LRU;
        }
        else if (miss_first == 128 && miss_second == 0) {
            policy = POLICY_FIFO;
        }
        else {
            policy = POLICY_RANDOM;
        }
    }

    /* Step 6: Report the inferred configuration */
    report(b, s, E, policy, write_allocate);
}
