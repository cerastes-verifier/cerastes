// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): item (4) with string atoms: `string(a) && string(b)` in the `ensures` only beside `r == (a == b)`: an earlier rule refuses the atom (`cerastes-string`, record 0075 item 3: a string atom in an `ensures` the `requires` does not hold), so the new rule is never reached; pins the combined outcome
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-string at the marked line (the existing outcome: read off frozen/base, which the new rule must not change), both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(const char *a, const char *b)
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == (a == b));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  bool s = same("ab", "cd");
  if (s) {
    return 1;
  }
  return 0;
}
