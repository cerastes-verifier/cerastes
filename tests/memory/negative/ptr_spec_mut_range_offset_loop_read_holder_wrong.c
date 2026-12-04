// expect: error invariant-entry @ L13
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_loop.c
// Pins: record 0067 item 10: closes the S55 survivor group "amount-raised of the loop's range-place permission row" of a loop over `reads_range(p + 1, n)` (ptr_spec_range_offset_loop_invariant_wrong.c's row 70): the function holds only a read fraction, which the loop's rows accept; the invariant's `p[1] < 0` does not hold at entry (invariant-entry at the invariant); a row that asked for write permission would add a permission error at the same line
// Pre-registered from record 0067 item 10, before any run: one `invariant-entry` at the invariant in both modes. UNSURE: the clause may fail again as `invariant-preserved` (a second error at the same line); the first run decides
#include <cerastes.h>

int search_negative(const int *p, int n, int x)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 1 <= n && n <= 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n + 1 && p[1] < 0) CERASTES_DECREASES(n + 1 - i) while (i <= n) {  // <- here
    if (p[i] == x) {
      return i;
    }
    i++;
  }
  return -1;
}
