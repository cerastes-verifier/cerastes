// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 4 and 5: the callee's `requires` row at an application of a `pure` function to a sequence expression holds when the argument meets it (the application's value is otherwise the default `sq_empty()`, which must not hide the row); the twin fails it (negative/seq_callee_requires_fail.c)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/h2_guard_dummy.c), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) nonempty_only(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) > 0)
{
  return s;
}

void in_requires(int x)
    CERASTES_REQUIRES(cerastes_seq_len(nonempty_only(cerastes_seq_of(int, 1))) == 1)
{
  (void)x;
}

void in_check(int x)
{
  CERASTES_CHECK(cerastes_seq_len(nonempty_only(cerastes_seq_of(int, x))) == 1);
  (void)x;
}
