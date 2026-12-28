/* stall_probe.c - checks that the stall counters can see each stall type on RTL.
 *   VAR=0  load-use: ld a1, 0(a0) immediately followed by add using a1        -> expect load_use > 0
 *   VAR=1  ldpi base: ldpi t0, 8(a0) followed by a read of a0                    -> expect ptr_stall > 0
 *   VAR=2  no hazard: independent adds only                                    -> expect all zero
 * The counted region is the asm block (mscratch window).  Return 0 = the program ran. */
#include <stdint.h>
#include "stall_window.h"

static uint64_t buf[8] __attribute__((aligned(8))) = {1, 2, 3, 4, 5, 6, 7, 8};

int main(void)
{
    uint64_t a0 = (uint64_t)buf, t0 = 0, a1 = 0, a2 = 0, r;
    STALL_WINDOW_ON();
#if VAR == 0
    __asm__ volatile(
        ".option norvc\n\t"
        "ld %[a1], 0(%[a0])\n\t"
        "add %[r], %[a1], %[a1]\n\t"
        ".option rvc\n\t"
        : [a1] "+r"(a1), [r] "=r"(r) : [a0] "r"(a0) : "memory");
#elif VAR == 1
    __asm__ volatile(
        ".option norvc\n\t"
        ".insn i 0x2b, 0, %[t0], %[a0], 8\n\t"   /* ldpi t0, 8(a0): a0 updated, t0 loaded */
        "add %[r], %[a0], %[a0]\n\t"              /* reads the updated base: PtrStallD */
        ".option rvc\n\t"
        : [t0] "=&r"(t0), [a0] "+r"(a0), [r] "=r"(r) : : "memory");
#else
    __asm__ volatile(
        ".option norvc\n\t"
        "add %[r], %[a1], %[a2]\n\t"
        "add %[r], %[r], %[a2]\n\t"
        ".option rvc\n\t"
        : [r] "=r"(r) : [a1] "r"(a1), [a2] "r"(a2));
#endif
    STALL_WINDOW_OFF();
    return (int)(r & 0) + 0;
}
