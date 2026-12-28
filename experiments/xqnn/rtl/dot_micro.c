/* dot_micro.c - pure dot-product microbenchmark on CV-Wally RTL.
 * One length-N INT8 dot product, N = 8 * NV packed 64-bit words, two variants:
 *   VAR=0  scalar   : 8 lb/lb + mul + add per element (the B1 inner loop, no custom instruction)
 *   VAR=1  qmac8    : one ld per operand word, one qmac8 per word (X0/X1 inner loop)
 * The result is checked against a C reference (REPORT=0 returns mismatches, 0 = pass).
 * REPORT=1 returns the cycles of the measured loop, REPORT=2 its instructions (minstret). */
#include <stdint.h>
#include "stall_window.h"

#ifndef NV
#define NV 64              /* 64 words = 512 INT8 products per call */
#endif
#ifndef VAR
#define VAR 1
#endif
#ifndef REPORT
#define REPORT 0
#endif

static int8_t A[8 * NV] __attribute__((aligned(8)));
static int8_t W[8 * NV] __attribute__((aligned(8)));

static inline uint64_t rd_cycle(void)   { uint64_t x; __asm__ volatile("csrr %0, mcycle" : "=r"(x)); return x; }
static inline uint64_t rd_instret(void) { uint64_t x; __asm__ volatile("csrr %0, minstret" : "=r"(x)); return x; }

static inline int32_t dot_scalar(const int8_t *a, const int8_t *w, int n)
{
    int32_t acc = 0;
    for (int i = 0; i < n; i++) acc += (int32_t)a[i] * (int32_t)w[i];
    return acc;
}

static inline int32_t dot_qmac8(const uint64_t *a, const uint64_t *w, int nw)
{
    int64_t acc = 0;
    for (int i = 0; i < nw; i++)
        __asm__ volatile(".insn r 0x0b, 0x0, 0x01, %0, %1, %2" : "+r"(acc) : "r"(a[i]), "r"(w[i]));
    return (int32_t)acc;
}

int main(void)
{
    uint32_t s = 0x2545F491u;
    for (int i = 0; i < 8 * NV; i++) {
        s = s * 1664525u + 1013904223u; A[i] = (int8_t)(s >> 24);
        s = s * 1664525u + 1013904223u; W[i] = (int8_t)(s >> 24);
    }
    int32_t ref = dot_scalar(A, W, 8 * NV);
    volatile int32_t got;
    uint64_t c0, c1, i0, i1;
    STALL_WINDOW_ON();
    c0 = rd_cycle(); i0 = rd_instret();
#if VAR == 0
    got = dot_scalar(A, W, 8 * NV);
#else
    got = dot_qmac8((const uint64_t *)A, (const uint64_t *)W, NV);
#endif
    c1 = rd_cycle(); i1 = rd_instret();
    STALL_WINDOW_OFF();
    if (REPORT == 0) return got != ref;
    return (int)((REPORT == 1 ? c1 - c0 : i1 - i0) & 0x3fffffff);
}
