// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_order.c
// Pins: 0065 item 7, 'Across qualifiers' (audit round C-a finding 8, question 531): record 0040 item 2 refuses a comparison of an `int *` with a `const int *` in a contract (it would let a contract hand back a writable pointer to a `const` object); a DIFFERENCE of the two states the same identity and is refused the same way, by the encoder: `r - p == 0` with `r` an `int *` result and `p` a `const int *`
// Corrected after the second end-to-end probe (edg-backend report 8; question 160): a bodiless `unconst` with no caller is never encoded ("nothing to verify", exit 2, no row), so `use_unconst` calls it; the row and its line are unchanged. UNSURE: whether the caller adds an error of its own (the probe did not reach it).
// Pre-registered from the orchestrator's correction (item 5), before any run: unsupported_expression, the tag of the 0040 item 2 pins (UNSURE: the tag and the line: the clause)
#include <cerastes.h>

int *unconst(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r - p == 0);  // <- here

int use_unconst(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  int *r = unconst(p);
  (void)r;
  return 0;
}
