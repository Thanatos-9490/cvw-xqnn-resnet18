/* stall_window.h - open / close the testbench stall counters (testbench.sv, +define+STALL_COUNT).
 * STALL_WINDOW_ON() writes 1 to mscratch; STALL_WINDOW_OFF() writes 0.  The CSR has no effect on the
 * design, and the counters read it only.  Without STALL_COUNT these are harmless CSR writes. */
#ifndef STALL_WINDOW_H
#define STALL_WINDOW_H
#define STALL_WINDOW_ON()  __asm__ volatile("csrwi mscratch, 1" ::: "memory")
#define STALL_WINDOW_OFF() __asm__ volatile("csrwi mscratch, 0" ::: "memory")
#endif
