// expect: error permission @ L14
// expect: error lifetime @ L18
// expect: internal-note internal check: well-formedness of the contract of `use` @ L14
// mode: c23, c++20
// twin: tests/memory/requires_count_read.c
// Pins: 0088 items 2a, 2c and 2e (E24): a `requires` that reads an unheld `*n`: the user's `permission` (in the contract's
// own method) and `lifetime`, and the well-formedness check of the contract, which fails beside them in the body's method,
// as a note
// Pre-registered from table T-0 (internal/pending/m4.8/s1/t0-table.md: the program once on the base in both modes, the two
// alike), before any run of this file: `permission` at the `requires`, `lifetime` at the use of `n`, one internal note at the `requires`
#include <cerastes.h>

void use(const int* a, const int* n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && *n <= 4)
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
    (void)a;
    (void)n;
}
