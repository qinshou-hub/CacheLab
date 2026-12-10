/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    int E = 1, s = 1, policy = POLICY_LRU;
    const uint32_t stride = 1u << (b + 9);
    /* This stride aliases every possible set geometry. */
    for (; E <= 16; ++E) {
        cache_flush();
        for (int i = 0; i <= E; ++i) cache_load(i * stride);
        int all = 1;
        for (int i = 0; i <= E; ++i)
            if (!cache_load(i * stride)) all = 0;
        if (!all) break;
    }
    /* E+1 blocks coexist exactly when the stride spreads over sets. */
    for (s = 1; s <= 9; ++s) {
        cache_flush();
        for (int i = 0; i <= E; ++i) cache_load((uint32_t)i << (b+s));
        int all = 1;
        for (int i = 0; i <= E; ++i)
            if (!cache_load((uint32_t)i << (b+s))) all = 0;
        if (!all) break;
    }
    cache_flush();
    cache_store(0);
    int wa = cache_load(0);
    if (E > 1) {
        int lru_ok = 1, fifo_ok = 1;
        for (int trial = 0; trial < 80; ++trial) {
            /* Touch the oldest line: LRU evicts 1; FIFO evicts 0.
             * Repeat independently for each probe so probes cannot interfere. */
            for (int probe = 0; probe < 2; ++probe) {
                cache_flush();
                for (int i = 0; i < E; ++i) cache_load(i * stride);
                cache_load(0);
                cache_load(E * stride);
                int hit = cache_load(probe * stride);
                if (hit != (probe == 0)) lru_ok = 0;
                if (hit != (probe == 1)) fifo_ok = 0;
            }
        }
        policy = lru_ok ? POLICY_LRU : fifo_ok ? POLICY_FIFO : POLICY_RANDOM;
    }
    report(b, s, E, policy, wa);
}
