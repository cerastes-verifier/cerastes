// expect: error overflow @ L9
// mode: c23, c++20
// twin: tests/memory/ptr_spec_diff_compare.c
// Pins: 0065 item 7, "Its overflow row": a comparison of the difference with an UNSIGNED operand (`q - p == n`, `unsigned long n`: C converts the difference) is not 'a signed operand of its type or a wider one', so the difference keeps its rows: an error at the requires clause. A pin-style twin of the positive's `q - p == k`
// Pre-registered from the orchestrator's correction to question 522 (item 7's paragraph: 'a comparison with an unsigned operand keeps its rows'), before any run: overflow at the requires. UNSURE ON THE CATEGORY: the correction says 'conversion or overflow' (the kept rows are the difference's overflow row, and C's conversion of a negative difference to unsigned may add a conversion row); if the first run prints conversion, or both on the one line, correct the row under question 160; the line is the clause
#include <cerastes.h>

int relate_unsigned(int *p, int *q, unsigned long n)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && q - p == n)  // <- here
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q))
{
  (void)p;
  (void)q;
  (void)n;
  return 0;
}
