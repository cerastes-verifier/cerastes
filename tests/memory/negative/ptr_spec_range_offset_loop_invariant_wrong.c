// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_loop.c
// Pins: 0065 item 8 with record 0060 item 11 (A2's twin): the loop over `reads_range(p + 1, n)` has an invariant that reads `p[0]`, just BELOW the place it holds: permission at the invariant ("this loop invariant reads `p[0]`, which this loop does not hold"); the clause is as plain as range_loop_invariant_element_unframed.c's `p[1] >= 0`, which registers ONE permission at the invariant line and no `invariant-entry` or `invariant-preserved` row (the failed permission row's assumption ends the path)
// Pre-registered from record 0065 item 8 and record 0060 item 11, before any run: one permission at the invariant line. UNSURE: (1) one error: the entry row and the back-edge row of one atom with one text print once (the driver's merge, as in range_loop_invariant_element_unframed.c), else two rows at L13
#include <cerastes.h>

int search_below(const int *p, int n, int x)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 0 <= n && n <= 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n + 1 && p[0] >= 0) CERASTES_DECREASES(n + 1 - i) while (i <= n) {  // <- here
    if (p[i] == x) {
      return i;
    }
    i++;
  }
  return -1;
}
