// expect: error overflow @ L11
// expect: error overflow @ L11
// mode: c23, c++20
// twin: tests/memory/ptr_spec_diff_compare.c
// Pins: 0065 item 7, "Its overflow row": the twin of the positive's `relate` with the difference an operand of `+ 1` instead of the direct operand of the comparison: `(q - p) + 1 == k` keeps the difference's overflow row as a user row, which cannot be proved under `live` atoms and an ordering alone (no fact bounds a block's length): ONE overflow error at the requires clause
// CORRECTED after the second end-to-end probe (edg-backend report 8; question 160): TWO overflow errors at the clause, two messages ('the difference `q - p` may not fit in `long`' and 'signed `long` addition may overflow'), so two rows; the harness counts errors. Both rows moved from L9 to L11 (one row and this line were added above).
// Pre-registered from record 0065 item 7 as corrected for question 522, before any run: overflow at the contract. UNSURE: the line (the clause, by 0037 item 7) and that it is the only error (the `+ 1` may add a second overflow row of its own at the same line)
#include <cerastes.h>

int relate_plus(int *p, int *q, int k)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && p <= q && (q - p) + 1 == k)  // <- here
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == k)
{
  (void)p;
  (void)q;
  return k;
}
