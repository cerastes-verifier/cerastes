// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 4 and 5 (Audit G should-fix 2): the automatic loop invariant `sq_in(s, lo, hi)` of a sequence ghost local the loop assigns: after the loop `s` is passed to a `pure` function whose implied `requires` is the element range of `signed char` (the invariant says nothing about the elements except the range, and the loop's own invariant does not either): provable only from the automatic invariant (auditor probe audit-g/i01_seq_range_after_loop.c)
// Pre-registered from Audit G (auditor-report-2.md, finding 2), before any run: verifies in both modes (twin: negative/ghost_seq_range_loop_overflow.c). Dropping or narrowing the automatic invariant makes it fail on the implied `requires` of `first_or_zero`
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int first_or_zero(cerastes_seq(signed char) s)
{
  return cerastes_seq_len(s) == 0 ? 0 : (int)cerastes_seq_at(s, 0);
}

int keep_range(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
{
  int i = 0;
  CERASTES_GHOST(cerastes_seq(signed char) s = cerastes_seq_empty(signed char));
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(s = cerastes_seq_concat(s, cerastes_seq_of(signed char, 1)));
    i = i + 1;
  }
  CERASTES_CHECK(first_or_zero(s) <= 127);
  return i;
}
