// expect: error permission @ L20
// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/forall_global_contract.c
// Pins: 0082 item 7 (F3), M8: the contract of `main` over a global array, which no atom can hold (`main` takes no `requires` and cannot name owns in its `ensures` alone, record 0063 item 7): the quantifier and the application are each reported where they stand, and nothing is assumed about g
// Pre-registered from record 0082 item 7 (F3) and the orchestrator's ruling of il-analyst-l2's report (main's contract over a global is `permission`), before this file was run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n) CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n)) { return a[0]; }

int g[4];

int main(void)
    CERASTES_ENSURES(cerastes_forall(nonneg, g, 4))
    CERASTES_ENSURES(first(g, 4) >= 0)
{
  return 0;
}
