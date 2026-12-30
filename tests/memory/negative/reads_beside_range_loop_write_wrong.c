// expect: error permission @ L17
// expect: internal-note internal check: an automatic permission invariant of this loop (decision 0038 item 3) @ L16
// mode: c23, c++20
// twin: tests/memory/reads_beside_range_loop_write.c
// Pins: 0088 items 2a, 2c and 2e (E10): a write through a `reads` element beside a second range, in a loop: the user's
// error, and the loop's automatic permission invariant, which fails beside it, as a note (exit status 1, not 3). The
// `invariant` and the `while` stand on one line: the internal row is at the `invariant` in C++20 and the `while` in C23
// Pre-registered from table T-0 (internal/pending/m4.8/s1/t0-table.md: the program once on the base in both modes, the two
// alike), before any run of this file: `permission` at the write and one internal note at the loop
#include <cerastes.h>

void f(int* p, int n, int* q, int m)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, m) && n > 0 && m > 0)
{
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 1) CERASTES_DECREASES(1 - i) while (i < 1) {
        p[0] = 1;
        i = i + 1;
    }
}
